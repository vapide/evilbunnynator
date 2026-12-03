#pragma once

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <string>

#include "../core/position_state.hpp"
#include "../core/types.hpp"

class Position;

// 768 -> 1024x2 -> 1, SCReLU

// weights file
class NNUEWeights {
 public:
  static constexpr int INPUT_SIZE = 768;  // 12 pieces x 64 squares (20-03)
  static constexpr int L1 = 1024;         // accumulator width, per perspective
};

// accumulator state and pointer to weights
class NNUE {
 public:
  static constexpr int L1 = NNUEWeights::L1;

  static int feature_index(int piece, int square, Color perspective) {
    // perspective to be added later transformation of piece and square when
    // perspective == BLACK

    return piece * 64 + square;
  }
};
