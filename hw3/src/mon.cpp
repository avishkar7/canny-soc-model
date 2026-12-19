// Source code adapted from “SystemC Training: The Definitive Guide to
// SystemC” by Doulos Ltd., 2015
#include "mon.h"
void Mon::monitor() {
  wait();
  while(true){
    cout << sc_time_stamp() << " : " << A << " * " << B << " = " << f << endl;
    sc_assert(f == A * B);
    wait();
  }
    sc_stop();
}