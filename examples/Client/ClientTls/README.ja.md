# ClientTls

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

TLS で暗号化してブローカーにつなぎます。クラウドのブローカーは、たいていこの方法を求めます。

## 仕組み

TLS を使うと、中身が読まれなくなり、証明書で相手が本物のブローカーかも確かめられます。TinyMQ の側は何も変わりません。`TinyMQClient` に渡す通信路を、`WiFiClientSecure` に替えるだけです。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)。

ボードのほかに、TLS を受け付けるブローカー(ふつうは 8883 番)と、その証明書に署名した認証局の証明書(PEM の形)が要ります。証明書は、ブローカーの提供元が案内しています。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |
| `kBroker` | ブローカーの名前。証明書に書いてあるとおりに |
| `kRootCa` | 認証局の証明書。`BEGIN` と `END` の行も含めて貼る |

## 試す

```
TinyMQ ClientTls
Address: 192.168.1.50
connected with TLS
```

## コードの要点

- 証明書には期限があるので、つなぐ前に NTP で時計を合わせます
- 試すだけなら `net.setInsecure()` で確認を省けますが、相手が本物かわからなくなります
- TLS は RAM を多く使います(ESP32 で数十 KB)
- このサンプルはビルドだけを確認しています。証明書とブローカーは、自分のもので試してください

## 次に

ユーザ名とパスワードも求められるなら [`ClientAuth`](../ClientAuth/README.ja.md) の `setCredentials()` を足します。
