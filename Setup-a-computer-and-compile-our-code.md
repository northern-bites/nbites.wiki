The [[Setting Up Your Computer]] page will walk you through how to get a machine set up for you whether you borrowed a machine or want to set up your own.

<!--
Once you have set up the computer go into the `nbites/src/man` directory and run the commands:

- `$ make cross`
- type c then g to configure and exit
- `$ make -j4`

The -j flag denotes how many threads to use. Depending on your processor you may want -j2 or -j4.

This should compile the robot code. Ideally the code will compile correctly the first time! If it does then you can try to run the Tool... Go into nbites/src/tool (rather than man) and first run 
`$ make config`

Make sure that CMAKE_BUILD_TYPE is set to true. If you get an error about protobufs, make sure that BUILD_PROTO is set to true.

Now type
`$ make tool -j4`     

to run the main tool. Feel free to play around with them!
-->

Computer already set up? Move on to [Learning Git](https://github.com/northern-bites/nbites/wiki/Learning-Git).