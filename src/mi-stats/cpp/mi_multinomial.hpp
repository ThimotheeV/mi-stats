#ifndef MI_MULTINOMIAL_HPP
#define MI_MULTINOMIAL_HPP

#include <stan/math/prim/prob/multinomial_lpmf.hpp>
#include <stan/math/prim/prob/multinomial_rng.hpp>

#include "./mi_rng.hpp"

inline double mi_multinomial_lpmf(std::vector<int> y, Eigen::ArrayX<double> theta) {
  try {
    return stan::math::multinomial_lpmf(y, theta);
  }
  catch (std::domain_error &e) {
    std::vector<int> tmp(theta.size(), 1);
    stan::math::multinomial_lpmf(tmp, theta);
    return -static_cast<double>(INFINITY);
  }
}

inline std::vector<int> mi_multinomial_rng(Eigen::ArrayX<double> theta, int N, mi_rng &rng) {
  return stan::math::multinomial_rng(theta, N, rng);
}

#endif
