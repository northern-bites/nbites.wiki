If you need to install Ubuntu first, start with [[Installing Linux]]. Make sure you have at least version 10.10 (Maverick Meerkat).

## 1. Install Necessary Packages ##

* Install a compiler. The easiest way to do this is

`$> sudo apt-get install build-essential`

* Install CMake. It should be version 2.8. 

`$> sudo apt-get install cmake`

* Install ccmake, the curses GUI for cmake.

`$> sudo apt-get install cmake-curses-gui`

* Install Git (and gitk, a useful GUI). You'll need to configure it, too. Check out [[Configuring Git]]

`$> sudo apt-get install git-core gitk`

* Install Sun Java. 

`$> sudo add-apt-repository ppa:sun-java-community-team/sun-java6`  
`$> sudo apt-get update`  
`$> sudo apt-get install sun-java6-jdk `

* Install python2.6-dev (you already get the non-dev one from build-essential)

`$> sudo apt-get install python2.6-dev`

* Install Boost.

`$> sudo apt-get install libboost-dev libboost-python-dev libboost-signals-dev`

* Install ZLib (compression)

`$> sudo apt-get install zlib1g-dev libmpfr-dev libmpfr1ldbl`

**Optional:** Install ccache

`$> sudo apt-get install ccache`

**Note:** If you'd prefer to use aptitude instead of apt-get (biased comparison [here](http://pthree.org/2007/08/12/aptitude-vs-apt-get/)), first run

`$> sudo apt-get install aptitude`

and replace all `apt-get`s above with `aptitude`

## 2. Setup Your .bashrc ##

Add the following lines to ~/.bashrc:

`export WEBOTS_HOME=/usr/local/webots`  
`export AL_DIR=/usr/local/nao`

In other words, run

`$> pico ~/.bashrc`

Then paste the two lines above into the file. You can add a comment, prefaced with a `#`, to remind yourself that those lines are for RoboCup. 

**Note:** MAKE SURE THERE IS NO TRAILING SLASH AFTER WEBOTS (ie /usr/local/webots/). IT WILL CAUSE AWFUL BUGS THAT WILL RUIN YOU. 

## 3. 