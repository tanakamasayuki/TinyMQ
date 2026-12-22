# ClientTls

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Connects to the broker encrypted with TLS, as most brokers in the cloud ask you to.

## How it works

With TLS nobody on the way can read the content, and the certificate proves that the broker is the real one. Nothing changes for TinyMQ: only the connection given to `TinyMQClient` becomes a `WiFiClientSecure`.

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi).

Besides the board you need a broker that accepts TLS (usually on port 8883) and the certificate, in PEM form, of the authority that signed the broker's. The broker's provider tells you which.

## Settings

At the top of the sketch.

| Name | Meaning |
|---|---|
| `kWifiSsid` / `kWifiPass` | Your Wi-Fi (not used on Ethernet boards) |
| `kBroker` | The broker's name, exactly as in its certificate |
| `kRootCa` | The authority's certificate, with the `BEGIN` and `END` lines |

## Try it

```
TinyMQ ClientTls
Address: 192.168.1.50
connected with TLS
```

## In the code

- Certificates have dates, so the clock is set by NTP before connecting
- For a quick try, `net.setInsecure()` skips the check, but then you cannot tell whether the broker is the real one
- TLS takes a lot of RAM (tens of KB on an ESP32)
- This example has only been compiled; try it with your own broker and certificate

## Next

If a user name and password are needed too, add `setCredentials()` from [`ClientAuth`](../ClientAuth/README.md).
