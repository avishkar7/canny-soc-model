Top helps bind all the modules and corresponding parameters together. 

Stimulus:
Sensitive to the clock edges, specifically clock positive edge of the testclk.

Multiplier:
Sensitive to changes in a and b, the constructor defines the action function where multiplication operation occurs.

Monitor:
Sensitive to the clock edges, specifically clock negative edge of the testclk.
Since we want the monitor to be active for entire simulation, we shall use a while loop.
Stim writes on the rising edge, Mult updates a delta cycle later, so by the falling edge f is stable and can be checked. 
while(true){
    cout << sc_time_stamp() << " : " << A << " * " << B << " = " << f << endl; //display and check the computed values from the
multiplier
    sc_assert(f == A * B);  //validates the values for correctness.
    wait();
}
SystemC assertion that validates the values for correctness. Simply check with negative case.
sc_assert(f == A * 5);
Runtime Validation error : Info: (I99) simulation aborted make: *** [Makefile:22: test] Aborted (core dumped)

The sc_time_stamp prints the testclk exactly at 10ns periodic cycle.
Output (excerpt):
5 ns : 100 * 200 = 20000
15 ns : -10 * 23 = -230
25 ns : 25 * -3 = -75
35 ns : 1 * 42 = 42
45 ns : 2 * 21 = 42