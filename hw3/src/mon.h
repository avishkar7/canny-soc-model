// Source code adapted from “SystemC Training: The Definitive Guide to
// SystemC” by Doulos Ltd., 2015
#include "systemc.h"
SC_MODULE(Mon) {
  sc_in<bool> Clk;
  sc_in<int> f;
  sc_in<int> A;  //decision to be made: if A and B are inputs or outputs. I think they should be inputs because the monitor is displaying the values of A and B, not driving them.
  sc_in<int> B;
  void monitor();
  SC_CTOR(Mon) {
    SC_THREAD(monitor);
    sensitive
        << Clk.neg(); // make the monitor sensitive to the falling edge of the
                      // clock signal by changing Clk.pos() into Clk.neg()
  }
};