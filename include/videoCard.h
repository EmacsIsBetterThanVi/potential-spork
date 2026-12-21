#ifndef VIDEOCARD_H
#define VIDEOCARD_H
#include "potentialSpork.h"
typedef struct VideoCard VideoCard;
struct VideoCard {
  uintmax_t vramSize;
  uint8_t * data;
  uint8_t (*read)(VideoCard*, uintmax_t);
  void (*write)(VideoCard*, uintmax_t, uint8_t);
  void (*dest)(VideoCard*);
  // TODO: Finish designing the VideoCard struct.
};
#endif