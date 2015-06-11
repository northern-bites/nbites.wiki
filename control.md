This document refers to [man/control](https://github.com/northern-bites/nbites/tree/master/src/man/control) and is intended to aid in defining new control functions and calling them from the java [[nbtool]].

The first step in defining a control function is to implement a c++ function with prototype 

`uint32_t functionName(Log * arg)`

The `arg` argument of the function will be the Log object which was sent to robot to call your function (more on this later).

Next, you need to add your function to the function map created in [init_fmap()](https://github.com/northern-bites/nbites/blob/master/src/man/control/control.cpp)