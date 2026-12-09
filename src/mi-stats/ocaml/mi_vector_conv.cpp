#ifndef MI_VECTOR_CONV_CPP
#define MI_VECTOR_CONV_CPP

#include <vector>

#include <caml/mlvalues.h>
#include <caml/alloc.h>
#include <caml/memory.h>
#include <caml/custom.h>
#include <caml/fail.h>

Eigen::ArrayX<double> arrayf2vector(value arrayf) {
  Eigen::ArrayX<double> vec(Wosize_val(arrayf));
  for(int i = 0; i < Wosize_val(arrayf); ++i) {
    vec[i] = Double_array_field(arrayf, i);
  }
  return vec;
}

std::vector<int> arrayi2vector(value arrayi) {
  std::vector<int> vec;
  vec.reserve(Wosize_val(arrayi));
  for(int i = 0; i < Wosize_val(arrayi); ++i) {
    vec.push_back(Int_val(Field(arrayi, i)));
  }
  return vec;
}

#endif
