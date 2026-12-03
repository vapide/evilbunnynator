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
  // 2 * (786432 + 1024 + 2048 + 1)
  // size_of(int16_t) * sum(weightcounts)
  static constexpr std::size_t FILE_SIZE = 1579010;
  static constexpr int INPUT_SIZE = 768;  // 12 pieces x 64 squares
  static constexpr int L1 = 1024;         // accumulator width, per perspective
                                   // feature-major so the column for feature f
                                   // is ft_weights[f*L1 ... f*L1+L1)
  int16_t ft_weights[INPUT_SIZE * L1] = {};
  int16_t ft_biases[L1] = {};
  int16_t out_weights[2 * L1] = {};  // [0,L1) side to move, [L1,2L1) opponent
  int16_t out_bias = 0;
};

// accumulator state and pointer to weights
class NNUE {
 public:
  static constexpr int L1 = NNUEWeights::L1;

  static int feature_index(int piece, int square, Color perspective) {
    if (perspective == BLACK) {
      square ^= 56;  // flips
      piece = (piece < 6) ? piece + 6 : piece - 6;
    }

    return piece * 64 + square;
  }
};
