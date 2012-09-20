### Overview
The QTool is the Northern Bites' offboard data inspection and management tool. You can learn a little about the technical specifics of the tool on [its dedicated wiki page](https://github.com/northern-bites/nbites/wiki/QTool). This tutorial will teach you how to create and add new modules to the QTool, expanding its functionality.


### Getting started with Qt
The QTool utilizes Qt, a graphical application framework from the friendly folks at Nokia. It's free, open-source, community managed, cross-platform, lightweight and extremely well documented. 

Qt is covered more in-depth on or [Qt guide] page, so before you get started with the QTool, read up on Qt and its capabilities there. Consider doing the linked Qt tutorial if this is your first time using a graphical C++ library.

### Explore the QTool
You're now ready to have a look around the QTool, see what it does and what you can add to it. To start the QTool, `cd` to `nbites/src/qtool` and then execute the following:

`make run`

This tells the C++ compiler to build and run all of the QTool code. If this is the first time you've done this, it may take quite a while - but don't worry, after this, everything you haven't changed won't need to be recompiled on subsequent runs. If you want to speed things up, you can try running `make` with the `-jX` argument, which tells cmake to split the compiling up into multiple jobs, and thus distribute the load over multiple cores of your computer. To find out how many cores you have, paste the following:

`cat /proc/cpuinfo | grep processor | wc -l`

and then run `make -j[that number]`.