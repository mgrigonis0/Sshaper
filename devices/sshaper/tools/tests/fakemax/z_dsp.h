#pragma once
#include "ext.h"
inline void dsp_setup(t_pxobject*, long) {}
inline void dsp_free(t_pxobject*) {}
inline void class_dspinit(t_class*) {}
inline double sys_getsr() { return 44100; }
