// Source code adapted from “SystemC Training: The Definitive Guide to
// SystemC” by Doulos Ltd., 2015
#include "mon.h"
#include "mult.h"
#include "stim.h"
#include "systemc.h"
SC_MODULE(Top) {
  sc_signal<int> asig, bsig, fsig;
  sc_clock testclk;
  Stim stim1;
  Mult uut;
  Mon mon1;
  SC_CTOR(Top)
      : testclk("testclk", 10, SC_NS), stim1("stim1"), uut("uut"),
        mon1("mon1") {
    stim1.A(asig);
    stim1.B(bsig);
    stim1.Clk(testclk);
    uut.a(asig);
    uut.b(bsig);
    uut.f(fsig);
    mon1.A.bind(asig);
    mon1.B.bind(bsig);
    mon1.f.bind(fsig);
    mon1.Clk.bind(testclk);
  }
};