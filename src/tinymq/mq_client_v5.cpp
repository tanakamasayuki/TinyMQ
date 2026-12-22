// The parts of the client engine only MQTT 5.0 needs. See ClientEngine::V5:
// nothing outside this file calls them directly.
#include "mq_client.h"

namespace tinymq {

const ClientEngine::V5 ClientEngine::kV5 = {
    &ClientEngine::v5ConnectProps, &ClientEngine::v5Connack, v5Sendable, v5Received, v5SubscriptionId,
};
const ClientEngine::Auth ClientEngine::kAuth = {&ClientEngine::handleAuth, &ClientEngine::authConnack};

bool ClientEngine::v5ConnectProps(uint8_t *buf, size_t cap)
{
    PropWriter w(buf, cap);
    if (sessionExpiry_)
        w.u32(kSessionExpiryInterval, sessionExpiry_);
    w.u16(kReceiveMaximum, TINYMQ_CLIENT_MAX_QOS2_IN);
    w.u32(kMaximumPacketSize, sizeof(rx_));
    w.copy(extraConnectProps_);
    connect_.props = w.result();
    return w.ok();
}

uint8_t ClientEngine::v5Connack(Bytes props)
{
    uint8_t r = checkProps(props, kInConnack);
    if (r != kSuccess)
        return r;
    PropReader pr(props);
    Property p;
    while (pr.next(p)) {
        switch (p.id) {
        case kAssignedClientIdentifier: {
            size_t n = p.data.len < sizeof(assigned_) - 1 ? p.data.len : sizeof(assigned_) - 1;
            memcpy(assigned_, p.data.data, n);
            assigned_[n] = 0;
            break;
        }
        case kServerKeepAlive:
            keepAlive_ = (uint16_t)p.value;
            break;
        case kReceiveMaximum:
            serverReceiveMax_ = (uint16_t)p.value;
            break;
        case kMaximumPacketSize:
            serverMaxPacket_ = p.value;
            break;
        case kMaximumQos:
            serverMaxQos_ = (uint8_t)p.value;
            break;
        case kRetainAvailable:
            serverRetain_ = p.value != 0;
            break;
        default:
            break;
        }
    }
    return kSuccess;
}

bool ClientEngine::v5Sendable(Bytes props)
{
    Property p;
    return checkProps(props, kInPublish) == kSuccess && !findProp(props, kTopicAlias, p) && !findProp(props, kSubscriptionIdentifier, p);
}

uint8_t ClientEngine::v5Received(Bytes props)
{
    uint8_t r = checkProps(props, kInPublish);
    Property p;
    if (r == kSuccess && findProp(props, kTopicAlias, p))
        r = kTopicAliasInvalid;  // we said Topic Alias Maximum 0
    return r;
}

Bytes ClientEngine::v5SubscriptionId(uint8_t *buf, size_t cap, uint32_t id)
{
    PropWriter w(buf, cap);
    w.varint(kSubscriptionIdentifier, id);
    return w.result();
}

// ---- enhanced authentication

bool ClientEngine::authConnack(Bytes props)
{
    Bytes method;
    if (!onAuth_ || !authMethod(method))
        return true;
    Property p;
    Bytes data = findProp(props, kAuthenticationData, p) ? p.data : Bytes();
    size_t n = 0;
    return onAuth_(kSuccess, method, data, nullptr, 0, n, onAuthCtx_);
}

bool ClientEngine::authMethod(Bytes &method) const
{
    Property p;
    if (!findProp(extraConnectProps_, kAuthenticationMethod, p))
        return false;
    method = p.data;
    return true;
}

bool ClientEngine::reauthenticate(Bytes data)
{
    Bytes method;
    if (state_ != State::Connected || connect_.version != kMqtt5 || !authMethod(method))
        return false;
    auth_ = &kAuth;
    reauth_ = true;
    return sendAuth(kReAuthenticate, data);
}

bool ClientEngine::sendAuth(uint8_t reason, Bytes data)
{
    Bytes method;
    authMethod(method);
    uint8_t buf[TINYMQ_MAX_TOPIC_LEN + TINYMQ_AUTH_DATA + 8];
    PropWriter w(buf, sizeof(buf));
    w.string(kAuthenticationMethod, method);
    if (data.len)
        w.string(kAuthenticationData, data);
    if (!w.ok()) {
        fail(kUnspecifiedError);
        return false;
    }
    Disconnect a;
    a.reason = reason;
    a.props = w.result();
    size_t n = encodeDisconnect(tx_, sizeof(tx_), kMqtt5, PacketType::Auth, a);
    return send(tx_, n);
}

void ClientEngine::handleAuth(const FixedHeader &h, const uint8_t *body, size_t len)
{
    Disconnect a;
    uint8_t r = decodeDisconnect(h, body, len, connect_.version, a);
    if (r == kSuccess)
        r = checkProps(a.props, kInAuth);
    Property p;
    Bytes ours;
    Bytes method = findProp(a.props, kAuthenticationMethod, p) ? p.data : Bytes();
    Bytes data = findProp(a.props, kAuthenticationData, p) ? p.data : Bytes();
    // continue while connecting; continue or success while re-authenticating
    bool expected = a.reason == kContinueAuthentication ? state_ == State::WaitConnack || reauth_
                                                         : a.reason == kSuccess && reauth_;
    if (r == kSuccess && (!authMethod(ours) || !method.equals(ours) || !expected))
        r = kProtocolError;
    if (r != kSuccess) {
        fail(r);
        return;
    }
    uint8_t reply[TINYMQ_AUTH_DATA];
    size_t n = 0;
    if (a.reason == kSuccess) {
        reauth_ = false;
        if (onAuth_ && !onAuth_(kSuccess, method, data, nullptr, 0, n, onAuthCtx_))
            fail(kUnspecifiedError);
        return;
    }
    if (!onAuth_ || !onAuth_(kContinueAuthentication, method, data, reply, sizeof(reply), n, onAuthCtx_) || n > sizeof(reply)) {
        fail(kUnspecifiedError);
        return;
    }
    sendAuth(kContinueAuthentication, Bytes(reply, (uint32_t)n));
}

}  // namespace tinymq
