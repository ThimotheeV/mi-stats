#ifndef MI_MULTINOMIAL_CPP
#define MI_MULTINOMIAL_CPP

#include "../cpp/mi_multinomial.hpp"
#include "./mi_error.cpp"
#include "./mi_rng.cpp"
#include "./mi_vector_conv.cpp"

extern "C" CAMLprim double mi_multinomial_lpmf_unwrapped(value y, value theta) {
  return mi_catch([&] { return mi_multinomial_lpmf(arrayi2vector(y), arrayf2vector(theta)); });
}

extern "C" CAMLprim value mi_multinomial_lpmf_wrapped(value y, value theta) {
  CAMLparam2(y, theta);
  CAMLreturn(caml_copy_double(mi_catch([&] {
    return mi_multinomial_lpmf(arrayi2vector(y), arrayf2vector(theta));
  })));
}

extern "C" CAMLprim value mi_multinomial_rng_unwrapped(value theta, value N, value mt) {
  std::vector<int> tmp = mi_catch([&] { return mi_multinomial_rng(arrayf2vector(theta), N, Mi_rng_val(mt)); });
  value tmp2 = caml_alloc(tmp.size(), 0);
  for(int i = 0; i < tmp.size(); i++) {
    Store_field(tmp2, i, Val_int(tmp[i]));
  }
  return tmp2;
}

extern "C" CAMLprim value mi_multinomial_rng_wrapped(value theta, value N, value mt) {
  CAMLparam3(theta, N, mt);
  std::vector<int> tmp = mi_catch([&] {
    return mi_multinomial_rng(arrayf2vector(theta), Long_val(N), Mi_rng_val(mt));
  });
  value tmp2 = caml_alloc(tmp.size(), 0);
  for(int i = 0; i < tmp.size(); i++) {
    Store_field(tmp2, i, Val_int(tmp[i]));
  }
  CAMLreturn(tmp2);
}

#endif