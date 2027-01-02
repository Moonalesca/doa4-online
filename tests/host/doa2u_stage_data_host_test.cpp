// Host test for the check of a stage's stage_dat.bin (src/doa4_doa2u_stage_data.h): a made-up file that is right passes,
// and with any one of its offsets, counts and indices wrong it does not.
//
// --file <stage_dat.bin> ... checks real files instead (by hand: they are game content).
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <limits>
#include <string>
#include <vector>

#include "../../src/doa4_doa2u_stage_data.h"

namespace {

using doa4::doa2u_stages::StageDataProblem;
using Bytes = std::vector<uint8_t>;

int checks = 0, failures = 0;

void Put16(Bytes& b, size_t at, uint32_t v) {
  b.at(at) = uint8_t(v >> 8);
  b.at(at + 1) = uint8_t(v);
}
void Put32(Bytes& b, size_t at, uint32_t v) {
  Put16(b, at, v >> 16);
  Put16(b, at + 2, v & 0xFFFFu);
}
void PutF(Bytes& b, size_t at, float v) {
  uint32_t bits;
  std::memcpy(&bits, &v, 4);
  Put32(b, at, bits);
}
uint32_t Get32(const Bytes& b, size_t at) {
  return uint32_t(b.at(at)) << 24 | uint32_t(b.at(at + 1)) << 16 | uint32_t(b.at(at + 2)) << 8 | b.at(at + 3);
}

void Right(const char* what, const Bytes& b) {
  ++checks;
  if (const std::string why = StageDataProblem(b); !why.empty()) {
    ++failures;
    std::printf("%s: refused: %s\n", what, why.c_str());
  }
}
void Wrong(const std::string& what, const Bytes& b, const std::string& names) {
  ++checks;
  const std::string why = StageDataProblem(b);
  if (why.empty() || why.find(names) == std::string::npos || why.find('\n') != std::string::npos) {
    ++failures;
    std::printf("%s: \"%s\" does not name \"%s\"\n", what.c_str(), why.c_str(), names.c_str());
  }
}

// Where the parts of one made-up block lie, counted from the start of the file.
struct Block {
  size_t head = 0, sec = 0, verts = 0, tris = 0, cells = 0, lists = 0, edge_verts = 0, edges = 0, fade = 0;
  uint32_t nv = 0, nt = 0, ne = 0, nx = 0, nz = 0, fades = 0;
};

// A floor of nx by nz cells with two triangles each, `ne` edges in a ring, and `fades` groups of i + 1 triangles.
Block Append(Bytes& b, uint32_t nx, uint32_t nz, uint32_t ne, uint32_t fades, uint32_t kind) {
  Block k;
  k.head = b.size();
  k.nx = nx, k.nz = nz, k.ne = ne, k.fades = fades;
  k.nv = (nx + 1) * (nz + 1), k.nt = nx * nz * 2;
  k.sec = k.head + 0x40;
  k.verts = k.sec + 0x28;
  k.tris = k.verts + k.nv * 16;
  k.cells = k.tris + k.nt * 8;
  k.lists = k.cells + nx * nz * 4;
  k.edge_verts = k.lists + nx * nz * 4;
  k.edges = k.edge_verts + ne * 12;
  k.fade = k.edges + ne * 12;
  size_t end = k.fade;
  if (fades) {
    end += 8 + fades * 24;
    for (uint32_t i = 0; i < fades; ++i) end += (i + 1) * 36;
  }
  b.resize(end);
  Put32(b, k.head, 0x40);
  std::memcpy(&b[k.head + 4], "D2UC", 4);
  const uint32_t words[] = {0x40, k.nv, k.nt, ne, nx, nz};
  for (size_t i = 0; i < 6; ++i) Put32(b, k.head + 8 + i * 4, words[i]);
  PutF(b, k.head + 0x20, -1.5f);
  PutF(b, k.head + 0x24, 2.0f);
  PutF(b, k.head + 0x28, 0.5f);
  Put32(b, k.head + 0x30, fades ? uint32_t(k.fade - k.head) : 0);
  Put32(b, k.head + 0x38, kind);
  const size_t parts[] = {k.verts, k.tris, k.cells, k.edge_verts, k.edges};
  for (size_t i = 0; i < 5; ++i) Put32(b, k.sec + i * 4, uint32_t(parts[i] - k.sec));
  uint32_t t = 0;
  for (uint32_t x = 0; x < nx; ++x) {
    for (uint32_t z = 0; z < nz; ++z) {
      const uint32_t v = x * (nz + 1) + z, corner[2][3] = {{v, v + 1, v + nz + 2}, {v, v + nz + 2, v + nz + 1}};
      const uint32_t cell = x * nz + z;
      Put16(b, k.cells + cell * 4, cell * 4);
      Put16(b, k.cells + cell * 4 + 2, 0x8002);
      for (const auto& c : corner) {
        for (size_t i = 0; i < 3; ++i) Put16(b, k.tris + t * 8 + i * 2, c[i]);
        Put16(b, k.lists + t * 2, t);
        ++t;
      }
    }
  }
  for (uint32_t e = 0; e < ne; ++e) {
    Put16(b, k.edges + e * 12, e);
    Put16(b, k.edges + e * 12 + 2, (e + 1) % ne);
  }
  if (fades) {
    std::memcpy(&b[k.fade], "FADE", 4);
    Put32(b, k.fade + 4, fades);
    uint32_t at = 8 + fades * 24;
    for (uint32_t i = 0; i < fades; ++i) {
      Put32(b, k.fade + 8 + i * 24 + 16, at);
      Put32(b, k.fade + 8 + i * 24 + 20, i + 1);
      at += (i + 1) * 36;
    }
  }
  return k;
}

struct Stage {
  Bytes b;
  Block upper, lower;
};
// Frozen Peaks has two blocks in its file, the others one.
Stage Two() {
  Stage s;
  s.upper = Append(s.b, 3, 2, 7, 3, 1);
  s.b.resize((s.b.size() + 15) & ~size_t(15));
  s.lower = Append(s.b, 2, 4, 5, 2, 1);
  Put32(s.b, 0x34, uint32_t(s.lower.head));
  return s;
}

void EachFieldOfABlock(const Stage& s, const Block& k, const std::string& part) {
  const uint32_t size = uint32_t(s.b.size());
  const auto with = [&](const char* what, size_t at, uint32_t v, const std::string& names) {
    Bytes b = s.b;
    Put32(b, at, v);
    Wrong(part + " " + what + " = " + std::to_string(v), b, names);
  };
  // 0xFFFFFFF0 + 0x40 and 0x10000000 * 16 are small numbers again in 32 bits.
  const uint32_t rest = uint32_t(size - k.head);
  for (uint32_t v : {rest, rest - 0x24u, 0xFFFFFFF0u, 0x41u, 0x42u}) with("section", k.head + 8, v, "the section");
  for (uint32_t v : {0u, k.nv * 1000u, 0x10000000u, 0xFFFFFFFFu}) with("points", k.head + 0x0C, v, "floor points");
  for (uint32_t v : {0u, 0x20000000u, 0xFFFFFFFFu}) with("triangles", k.head + 0x10, v, "triangles");
  for (uint32_t v : {k.ne + size / 12u, 0x15555556u, 0xFFFFFFFFu}) with("edges", k.head + 0x14, v, "edges");
  for (size_t at : {0x18u, 0x1Cu}) {
    for (uint32_t v : {0u, size, 0x40000000u, 0x80000000u, 0xFFFFFFFFu}) with("cells", k.head + at, v, "cells");
  }
  for (uint32_t nx : {0x80000000u, 0x80000001u}) {
    Bytes b = s.b;  // the number of cells is 2^32, and 2 more
    Put32(b, k.head + 0x18, nx);
    Put32(b, k.head + 0x1C, 2u);
    Wrong(part + " cells 2^32", b, "cells");
  }
  const struct { size_t at; const char* names; } offsets[] = {
      {0x00, "floor points"}, {0x04, "triangles"}, {0x08, "cells"}, {0x0C, "edge points"}, {0x10, "edges"}};
  for (const auto& o : offsets) {
    const uint32_t old = Get32(s.b, k.sec + o.at);
    for (uint32_t v : {uint32_t(size - k.sec), 0xFFFFFFF0u, old + 1u, old + 2u}) with("offset", k.sec + o.at, v, o.names);
  }
  // the edge points end where the edges begin
  with("edge points behind the edges", k.sec + 0x0C, Get32(s.b, k.sec + 0x10) + 12u, "edge points");
  with("edge points cut", k.sec + 0x0C, Get32(s.b, k.sec + 0x0C) + 4u, "edge points");

  for (size_t at : {0x20u, 0x24u, 0x28u, 0x2Cu}) {
    for (float v : {std::numeric_limits<float>::quiet_NaN(), std::numeric_limits<float>::infinity()}) {
      Bytes b = s.b;
      PutF(b, k.head + at, v);
      Wrong(part + " place or size", b, "place or size");
    }
  }
  for (float v : {0.0f, -0.5f}) {
    Bytes b = s.b;
    PutF(b, k.head + 0x28, v);
    Wrong(part + " size of a cell", b, "place or size");
  }

  const auto with16 = [&](const char* what, size_t at, uint32_t v, const std::string& names) {
    Bytes b = s.b;
    Put16(b, at, v);
    Wrong(part + " " + what + " = " + std::to_string(v), b, names);
  };
  for (uint32_t t : {0u, k.nt - 1u}) {
    for (uint32_t c = 0; c < 3; ++c) with16("corner", k.tris + t * 8 + c * 2, k.nv, "triangle " + std::to_string(t));
  }
  const uint32_t n_cells = k.nx * k.nz, in_lists = uint32_t(size - k.lists);
  for (uint32_t c : {0u, n_cells - 1u}) {
    const std::string cell = "cell " + std::to_string(c);
    with16("list", k.cells + c * 4, in_lists, cell);
    with16("list", k.cells + c * 4, 1u, cell);
    with16("length", k.cells + c * 4 + 2, 0xFFFFu, cell);
    with16("triangle", k.lists + c * 4, k.nt, cell);
    with16("triangle", k.lists + c * 4 + 2, 0xFFFFu, cell);
  }
  for (uint32_t e : {0u, k.ne - 1u}) {
    for (uint32_t c = 0; c < 2; ++c) with16("end", k.edges + e * 12 + c * 2, k.ne, "edge " + std::to_string(e));
  }

  for (uint32_t v : {rest, rest - 4u, 0xFFFFFFF0u, uint32_t(k.fade - k.head) + 1u, 0x40u}) {
    with("fade part", k.head + 0x30, v, "the fading walls");
  }
  for (uint32_t v : {0u, 33u, 0x0AAAAAABu, 0xFFFFFFFFu}) with("groups", k.fade + 4, v, "the fading walls");
  for (uint32_t g = 0; g < k.fades; ++g) {
    const size_t at = k.fade + 8 + g * 24;
    const std::string group = "fading wall " + std::to_string(g + 1);
    for (uint32_t v : {uint32_t(size - k.fade), 0xFFFFFFF0u, Get32(s.b, at + 16) + 2u}) with("triangles at", at + 16, v, group);
    for (uint32_t v : {2049u, 0x071C71C8u, 0xFFFFFFFFu}) with("triangles", at + 20, v, group);
  }
}

void TheFile() {
  const Stage s = Two();
  Wrong("nothing", {}, "no DOA2U stage");
  Wrong("a short file", Bytes(s.b.begin(), s.b.begin() + 0x3F), "no DOA2U stage");
  for (size_t at : {4u, 7u}) {
    Bytes b = s.b;
    b[at] ^= 1;
    Wrong("the mark", b, "no DOA2U stage");
  }
  // Cut anywhere: the last byte belongs to the last triangle of the lower block's last fading wall.
  Wrong("cut by one byte", Bytes(s.b.begin(), s.b.end() - 1), "fading wall");
  for (size_t n = 0x40; n < s.b.size(); n += 4) Wrong("cut at " + std::to_string(n), Bytes(s.b.begin(), s.b.begin() + n), "");

  for (uint32_t v : {uint32_t(s.b.size()), uint32_t(s.b.size()) - 0x3Cu, 0xFFFFFFF0u, uint32_t(s.lower.head) + 1u,
                     uint32_t(s.lower.head) + 4u, 4u}) {
    Bytes b = s.b;
    Put32(b, 0x34, v);
    Wrong("lower part = " + std::to_string(v), b, "the lower part");
  }
  Bytes b = s.b;
  b[s.lower.head + 4] ^= 1;
  Wrong("the lower part's mark", b, "the lower part");
}

int RealFiles(int n, char** paths) {
  for (int i = 0; i < n; ++i) {
    std::ifstream in(paths[i], std::ios::binary);
    const Bytes b((std::istreambuf_iterator<char>(in)), {});
    const std::string why = StageDataProblem(b);
    std::printf("%s: %zu bytes: %s\n", paths[i], b.size(), why.empty() ? "right" : why.c_str());
  }
  return 0;
}

}  // namespace

int main(int argc, char** argv) {
  if (argc > 2 && std::string(argv[1]) == "--file") return RealFiles(argc - 2, argv + 2);
  const Stage two = Two();
  Right("two blocks", two.b);
  EachFieldOfABlock(two, two.upper, "upper");
  EachFieldOfABlock(two, two.lower, "lower");
  Stage one;
  one.upper = Append(one.b, 4, 4, 6, 1, 2);
  Right("one block", one.b);
  EachFieldOfABlock(one, one.upper, "single");
  Stage plain;
  plain.upper = Append(plain.b, 1, 1, 3, 0, 3);
  Right("no fading walls", plain.b);
  // 32 fading walls are the most the game takes, and an empty one is allowed.
  Stage many;
  many.upper = Append(many.b, 1, 1, 3, 32, 3);
  Right("32 fading walls", many.b);
  Put32(many.b, many.upper.fade + 8 + 20, 0);
  Right("an empty fading wall", many.b);
  TheFile();
  std::printf("%s: %d checks, %d failures\n", failures ? "FAILED" : "PASSED", checks, failures);
  return failures ? 1 : 0;
}
