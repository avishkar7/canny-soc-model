// Source code adapted from “SystemC Training: The Definitive Guide to
// SystemC” by Doulos Ltd., 2015
#include "stim.h"
void Stim::stimulus() {
  wait();
  A = 100;
  B = 200;
  wait();
  A = -10;
  B = 23;
  wait();
  A = 25;
  B = -3;
  wait();
  A = 1;
  B = 42;
  wait();
  A = 2;
  B = 21;
  wait();
  A = 3;
  B = 14;
  wait();
  A = 6;
  B = 7;
  wait();
  A = 7;
  B = 6;
  wait();
  A = 14;
  B = 3;
  wait();
  A = 21;
  B = 2;
  wait(); 
  A = 42;
  B = 1;
  wait();
  sc_stop();
}