#ifndef MMIO_H
#define MMIO_H
#include "potentialSpork.h"
typedef struct MMIO MMIO;
struct MMIO {
  uintmax_t MMIOsize;
  uint8_t * data;
  uint8_t (*read)(MMIO*, uintmax_t);
  void (*write)(MMIO*, uintmax_t, uint8_t);
  void (*dest)(MMIO*);
  // TODO: Finish designing the MMIO struct.
};
#endif