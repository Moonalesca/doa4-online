package wire

import (
	"crypto/ecdh"
	"crypto/hmac"
	"crypto/sha512"
	"encoding/binary"
	"fmt"
)

// Mac16 is mac16(key, msg): the first 16 bytes of HMAC-SHA-512(key, msg).
func Mac16(key, msg []byte) [16]byte {
	h := hmac.New(sha512.New, key)
	h.Write(msg)
	var out [16]byte
	copy(out[:], h.Sum(nil))
	return out
}

// SessionKey derives the handshake's transcript and session key (WIRE.md W1):
// T = SHA-512(HELLO body + CHALLENGE body), K = the first 32 bytes of
// SHA-512(X25519(own eph secret, peer eph public) + T). An all-zero X25519
// result is refused.
func SessionKey(ownEphSecret, peerEphPublic, helloBody, challengeBody []byte) (key [32]byte, transcript [64]byte, err error) {
	if len(ownEphSecret) != 32 || len(peerEphPublic) != 32 {
		return key, transcript, fmt.Errorf("%w: secret %d, public %d bytes, want 32", ErrKeySize, len(ownEphSecret), len(peerEphPublic))
	}
	priv, err := ecdh.X25519().NewPrivateKey(ownEphSecret)
	if err != nil {
		return key, transcript, fmt.Errorf("%w: %v", ErrKeySize, err)
	}
	pub, err := ecdh.X25519().NewPublicKey(peerEphPublic)
	if err != nil {
		return key, transcript, fmt.Errorf("%w: %v", ErrKeySize, err)
	}
	shared, err := priv.ECDH(pub)
	// crypto/ecdh itself refuses an all-zero X25519 result; the explicit check
	// below keeps the rule visible here whatever the library does.
	if err != nil || isZero(shared) {
		return key, transcript, ErrZeroShared
	}
	th := sha512.New()
	th.Write(helloBody)
	th.Write(challengeBody)
	copy(transcript[:], th.Sum(nil))
	kh := sha512.New()
	kh.Write(shared)
	kh.Write(transcript[:])
	copy(key[:], kh.Sum(nil))
	return key, transcript, nil
}

func isZero(b []byte) bool {
	var acc byte
	for _, c := range b {
		acc |= c
	}
	return acc == 0
}

// ChallengeSignMsg is what CHALLENGE's sig signs:
// "D4RO-srv-v1" + HELLO body + server_eph + server_nonce.
func ChallengeSignMsg(helloBody []byte, serverEph [32]byte, serverNonce [16]byte) []byte {
	m := make([]byte, 0, 11+len(helloBody)+32+16)
	m = append(m, "D4RO-srv-v1"...)
	m = append(m, helloBody...)
	m = append(m, serverEph[:]...)
	return append(m, serverNonce[:]...)
}

// SigninSignMsg is what SIGNIN's sig signs: "D4RO-cli-v1" + T.
func SigninSignMsg(transcript [64]byte) []byte {
	return append([]byte("D4RO-cli-v1"), transcript[:]...)
}

// Hello1Mac is HELLO1's mac: mac16(udp_ticket, "udp-hello" + number + cookie + counter).
func Hello1Mac(ticket [16]byte, number uint32, cookie [16]byte, counter uint32) [16]byte {
	m := []byte("udp-hello")
	m = binary.LittleEndian.AppendUint32(m, number)
	m = append(m, cookie[:]...)
	m = binary.LittleEndian.AppendUint32(m, counter)
	return Mac16(ticket[:], m)
}

// UdpPingMac is the room side PING's mac: mac16(udp_ticket, "udp-ping" + number + t_ms).
func UdpPingMac(ticket [16]byte, number, tMs uint32) [16]byte {
	m := []byte("udp-ping")
	m = binary.LittleEndian.AppendUint32(m, number)
	m = binary.LittleEndian.AppendUint32(m, tMs)
	return Mac16(ticket[:], m)
}
