/*
  Copyright © 2013 Eightomic
  eightomic@proton.me
*/

#include <stddef.h>

void neutrinosort0(int *elements, size_t elements_length) {
  int element;
  size_t gap;
  size_t i = 1;
  size_t j;
  size_t k;

  while (i < elements_length) {
    if (elements[i - 1] <= elements[i]) {
      i++;
      continue;
    }

    element = elements[i];
    j = i;

    if (elements[0] <= element) {
      if (i > 64) {
        gap = i >> 2;
        k = i;

        while (gap > 15) {
          if (elements[k - gap] > element) {
            k -= gap;
            gap = k >> 1;
            continue;
          }

          gap >>= 2;
        }

        if (elements[k - (k >> 1)] > element) {
          k -= k >> 1;
        }

        while (j > k) {
          elements[j] = elements[j - 1];
          j--;
        }
      }

      while (elements[j - 1] > element) {
        elements[j] = elements[j - 1];
        j--;
      }

      elements[j] = element;
      i++;
      continue;
    }

    while (j) {
      elements[j] = elements[j - 1];
      j--;
    }

    elements[j] = element;
    i++;
  }
}
