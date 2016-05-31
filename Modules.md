##### Table of Contents  
[1. Protobufs](#1. protobufs)   


### 1. Protobufs
[protobufs](https://developers.google.com/protocol-buffers/docs/overview) are one of *man*'s most important means of passing information around.  Via CMake and co, the .proto files storied in [share/messages](https://github.com/northern-bites/nbites/tree/master/src/share/messages) are semi-automatically compiled when you build *man*.  To (re)compile their java equivalents for nbtool, run [GENERATEproto](https://github.com/northern-bites/nbites/blob/master/src/nbtool/GENERATEproto).  This will search *share/messages* for .proto files and [protoc](https://developers.google.com/protocol-buffers/docs/javatutorial#compiling-your-protocol-buffers) them into the appropriate place for building with nbtool.

This is **not** automatically done when `RUNnbtool` or `BUILDnbtool` is executed.
[top](#Table of Contents)