#pragma once

#include "quantum.h"

// The matrix of smallcat/uni, which is the size of QMK's test matrix.
// clang-format off
#define LAYOUT( \
         k01, k02, k03,                 k06, k07, k08, \
    k10, k11, k12, k13, k14,       k15, k16, k17, k18, k19, \
         k21, k22, k23,                 k26, k27, k28, \
                   k30, k31,       k35, k36 \
) { \
    {KC_NO, k01,   k02,   k03,   KC_NO, KC_NO, k06,   k07,   k08,   KC_NO}, \
    {k10,   k11,   k12,   k13,   k14,   k15,   k16,   k17,   k18,   k19  }, \
    {KC_NO, k21,   k22,   k23,   KC_NO, KC_NO, k26,   k27,   k28,   KC_NO}, \
    {k30,   k31,   KC_NO, KC_NO, KC_NO, k35,   k36,   KC_NO, KC_NO, KC_NO} \
}
// clang-format on
