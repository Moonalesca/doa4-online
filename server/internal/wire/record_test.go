package wire

import (
	"bytes"
	"encoding/binary"
	"errors"
	"fmt"
	"strings"
	"testing"
)

func TestRecordEncodeDecodeRoundTripAndOrder(t *testing.T) {
	// Empty record encodes to 2 zero bytes.
	empty, err := EncodeRecord(map[string]string{})
	if err != nil || !bytes.Equal(empty, []byte{0, 0}) {
		t.Fatalf("EncodeRecord(empty) = (%x, %v), want (0000, nil)", empty, err)
	}
	decEmpty, err := DecodeRecord(empty)
	if err != nil || len(decEmpty) != 0 {
		t.Fatalf("DecodeRecord(empty) = (%v, %v), want empty map", decEmpty, err)
	}

	// Keys are encoded in sorted order, matching C++ doa4::rpo::wire::EncodeRecord.
	in := map[string]string{
		"open_public":    "2",
		"filled_public":  "1",
		"open_private":   "1",
		"filled_private": "0",
	}
	got, err := EncodeRecord(in)
	if err != nil {
		t.Fatalf("EncodeRecord: %v", err)
	}
	want := []byte{
		4, 0,
		14, 'f', 'i', 'l', 'l', 'e', 'd', '_', 'p', 'r', 'i', 'v', 'a', 't', 'e', 1, 0, '0',
		13, 'f', 'i', 'l', 'l', 'e', 'd', '_', 'p', 'u', 'b', 'l', 'i', 'c', 1, 0, '1',
		12, 'o', 'p', 'e', 'n', '_', 'p', 'r', 'i', 'v', 'a', 't', 'e', 1, 0, '1',
		11, 'o', 'p', 'e', 'n', '_', 'p', 'u', 'b', 'l', 'i', 'c', 1, 0, '2',
	}
	if !bytes.Equal(got, want) {
		t.Fatalf("EncodeRecord bytes mismatch:\ngot:  %x\nwant: %x", got, want)
	}
	out, err := DecodeRecord(got)
	if err != nil || len(out) != len(in) {
		t.Fatalf("DecodeRecord = (%v, %v)", out, err)
	}
	for k, v := range in {
		if out[k] != v {
			t.Fatalf("DecodeRecord[%q] = %q, want %q", k, out[k], v)
		}
	}

	// Every strict prefix fails with ErrShort; an extra trailing byte fails with ErrTrailing.
	for n := 0; n < len(got); n++ {
		if _, err := DecodeRecord(got[:n]); !errors.Is(err, ErrShort) {
			t.Fatalf("DecodeRecord(len %d) err = %v, want ErrShort", n, err)
		}
	}
	if _, err := DecodeRecord(append(append([]byte{}, got...), 0)); !errors.Is(err, ErrTrailing) {
		t.Fatalf("DecodeRecord(trailing) err = %v, want ErrTrailing", err)
	}
}

func TestRecordBoundsAndDuplicateKey(t *testing.T) {
	// Duplicate key is rejected.
	dup := []byte{2, 0, 1, 'a', 1, 0, '1', 1, 'a', 1, 0, '2'}
	if _, err := DecodeRecord(dup); !errors.Is(err, ErrValue) {
		t.Fatalf("DecodeRecord(dup) err = %v, want ErrValue", err)
	}

	// Over MaxRecordPairs (64) rejected on both encode and decode.
	tooMany := make(map[string]string, MaxRecordPairs+1)
	for i := 0; i <= MaxRecordPairs; i++ {
		tooMany[fmt.Sprintf("k%02d", i)] = "v"
	}
	if _, err := EncodeRecord(tooMany); !errors.Is(err, ErrBound) {
		t.Fatalf("EncodeRecord(65 pairs) err = %v, want ErrBound", err)
	}
	hdr := make([]byte, 2)
	binary.LittleEndian.PutUint16(hdr, MaxRecordPairs+1)
	if _, err := DecodeRecord(hdr); !errors.Is(err, ErrBound) {
		t.Fatalf("DecodeRecord(65 pairs) err = %v, want ErrBound", err)
	}

	// Key > 255 bytes rejected on encode.
	if _, err := EncodeRecord(map[string]string{strings.Repeat("k", 256): "v"}); !errors.Is(err, ErrBound) {
		t.Fatalf("EncodeRecord(256-byte key) err = %v, want ErrBound", err)
	}

	// Total size > MaxRecord rejected on encode and decode.
	if _, err := EncodeRecord(map[string]string{"a": strings.Repeat("v", MaxRecord)}); !errors.Is(err, ErrBound) {
		t.Fatalf("EncodeRecord(oversized) err = %v, want ErrBound", err)
	}
	if _, err := DecodeRecord(make([]byte, MaxRecord+1)); !errors.Is(err, ErrBound) {
		t.Fatalf("DecodeRecord(oversized) err = %v, want ErrBound", err)
	}
}
