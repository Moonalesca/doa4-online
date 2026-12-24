package wire

import (
	"encoding/binary"
	"fmt"
	"sort"
)

// MaxRecordPairs is the maximum number of key/value pairs in an encoded room
// record (matches C++ doa4::rpo::wire::kMaxRecordPairs).
const MaxRecordPairs = 64

// EncodeRecord encodes a room record map in the wire format shared with C++
// doa4::rpo::wire::EncodeRecord: little-endian u16 count, then per pair in
// sorted key order: u8 key length, key bytes, little-endian u16 value length,
// value bytes. At most MaxRecordPairs pairs and MaxRecord bytes total.
func EncodeRecord(rec map[string]string) ([]byte, error) {
	if len(rec) > MaxRecordPairs {
		return nil, fmt.Errorf("%w: record pairs %d exceeds %d", ErrBound, len(rec), MaxRecordPairs)
	}
	keys := make([]string, 0, len(rec))
	for k := range rec {
		keys = append(keys, k)
	}
	sort.Strings(keys)

	b := make([]byte, 2, 2+len(keys)*16)
	binary.LittleEndian.PutUint16(b[:2], uint16(len(keys)))
	for _, k := range keys {
		v := rec[k]
		if len(k) > 255 {
			return nil, fmt.Errorf("%w: record key length %d exceeds 255", ErrBound, len(k))
		}
		if len(v) > MaxRecord {
			return nil, fmt.Errorf("%w: record value length %d exceeds %d", ErrBound, len(v), MaxRecord)
		}
		if len(b)+1+len(k)+2+len(v) > MaxRecord {
			return nil, fmt.Errorf("%w: record size exceeds %d", ErrBound, MaxRecord)
		}
		b = append(b, uint8(len(k)))
		b = append(b, k...)
		b = binary.LittleEndian.AppendUint16(b, uint16(len(v)))
		b = append(b, v...)
	}
	return b, nil
}

// DecodeRecord decodes a room record blob encoded by EncodeRecord. Rejects
// blobs over MaxRecord bytes, pair counts over MaxRecordPairs, duplicate keys,
// truncated data, or trailing bytes.
func DecodeRecord(b []byte) (map[string]string, error) {
	if len(b) > MaxRecord {
		return nil, fmt.Errorf("%w: record size %d exceeds %d", ErrBound, len(b), MaxRecord)
	}
	if len(b) < 2 {
		return nil, fmt.Errorf("%w: record count", ErrShort)
	}
	n := int(binary.LittleEndian.Uint16(b[:2]))
	if n > MaxRecordPairs {
		return nil, fmt.Errorf("%w: record pairs %d exceeds %d", ErrBound, n, MaxRecordPairs)
	}
	pos := 2
	out := make(map[string]string, n)
	for i := 0; i < n; i++ {
		if pos >= len(b) {
			return nil, fmt.Errorf("%w: record key length", ErrShort)
		}
		klen := int(b[pos])
		pos++
		if len(b)-pos < klen+2 {
			return nil, fmt.Errorf("%w: record key/value header", ErrShort)
		}
		key := string(b[pos : pos+klen])
		pos += klen
		vlen := int(binary.LittleEndian.Uint16(b[pos : pos+2]))
		pos += 2
		if len(b)-pos < vlen {
			return nil, fmt.Errorf("%w: record value", ErrShort)
		}
		val := string(b[pos : pos+vlen])
		pos += vlen
		if _, dup := out[key]; dup {
			return nil, fmt.Errorf("%w: duplicate record key", ErrValue)
		}
		out[key] = val
	}
	if pos != len(b) {
		return nil, fmt.Errorf("%w: %d bytes after record", ErrTrailing, len(b)-pos)
	}
	return out, nil
}
