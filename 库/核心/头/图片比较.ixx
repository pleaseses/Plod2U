module;
#include <SDL3/SDL.h>

export module 图片比较;

import 引擎核心;

export float 比较两个表面的相似度(SDL_Surface* 表面一, SDL_Surface* 表面二);
