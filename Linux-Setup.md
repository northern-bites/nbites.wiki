If you need to install Ubuntu first, start with [[Installing Linux]] to see how you can dual boot Ubuntu or check out virtual solutions such as Parallels to get Ubuntu running under your current OS. Make sure you have at least version 11.10.

__NOTE:__ We do not support 64-bit Linux! The setup process described below will only set up a 32-bit machine. (It is possible to run our code on a 64-bit machine, but you're on your own. Good luck!)

# How To Set Up#

Install Git (and gitk, a useful GUI):

`$> sudo apt-get install git-core gitk`

The following script will take care of the name/email section of configuring git, but if you want further customization (and you do) see: [[Configuring Git]].

Once you HAVE THE CODE DOWNLOADED, CD into nbites/util/scripts and run, with [naoqi version] being the latest version of Naoqi (as of June 2013, 1.14.3)

`$> ./linux_setup.sh [naoqi version]`

This script sets up a Linux machine with all necessary software and files. Make sure to keep an eye out for the script running or else it might time out on parts where user input is required! Also follow the instructions shown at the end of running the script.

# A Description of The Above Script: #

We wrote the linux_setup script to make the rather complicated setup process automated. The steps below
describe what it actually does to your computer. You can also check out the code itself.

## 1. Install Necessary Packages ##

* Install a compiler. The easiest way to do this is

`$> sudo apt-get install build-essential`

* Install CMake. It should be version 2.8. 

`$> sudo apt-get install cmake`

* Install curl. (?)

`$> sudo apt-get install curl`  

* Install ccmake, the curses GUI for cmake.

`$> sudo apt-get install cmake-curses-gui`

* Install Git (and gitk, a useful GUI). You'll need to configure it, too. Check out [[Configuring Git]].

`$> sudo apt-get install git-core gitk`

* Optional: Install Sun Java. We no longer use our Java TOOL, but it is still around in our code base.

`$> sudo add-apt-repository ppa:sun-java-community-team/sun-java6`  
`$> sudo apt-get update`  
`$> sudo apt-get install sun-java6-jdk `
`$> sudo update-java-alternatives -s java-6-sun`

Tab through the agreement and accept.

* Install python2.6-dev (?)

`$> sudo apt-get install python2.6-dev`  

* Install libmpfr1ldbl, a legacy version of libmpfr needed for gcc to work  

`$> sudo apt-get install libmpfr1ldbl`

* Install Boost (libraries that our code depends on)

`$> sudo apt-get install libboost-dev libboost-python-dev libboost-signals-dev`  

* Install ZLib (compression)

`$> sudo apt-get install zlib1g-dev`  

* Optional: Install ant so that you can build the tool. (The old TOOL)

`$> sudo apt-get install ant`  

* Install ccache

`$> sudo apt-get install ccache`

**Note:** If you'd prefer to use aptitude instead of apt-get (biased comparison [here](http://pthree.org/2007/08/12/aptitude-vs-apt-get/)), first run

`$> sudo apt-get install aptitude`

and replace all `apt-get`s above with `aptitude`

## 2. Setup Your .bashrc ##

Add the following line to ~/.bashrc:
 
`source /home/ecat/nbites/lib/nbites.bash`

In other words, run

`$> pico ~/.bashrc`

Then paste the line above into the file. You can add a comment, prefaced with a `#`, to remind yourself that that line is for RoboCup. It creates a link to the file we're about to create...

So create a file in nbites/lib called "nbites.bash" which should contain the following lines:

`export NBITES_DIR=<path-to-nbites-dir>`  
`export AL_DIR=<path-to-naoqi-sdk>`  
`export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:<path-to-nbites-dir>/ext/lib`  
`export PATH=$nbites_dir/ext/bin:$PATH`  

## 3. Install NaoQi ##

Download the latest SDK from the server, link [here](https://robocup.bowdoin.edu/files/software/nao/NaoQi/).

Extract this file and move it to a suitable place, usually nbites/lib/naoqi-sdk-[version]-linux. This location may change based on personal preference. In other words, run, in the directory where you downloaded the file

`$> tar -xvzf [filename].tar.gz`

Then move the file using

`$> mv [extracted file] <path-to-nbites-dir>/lib/naoqi-sdk-[version]-linux`  

Also download the ext ([32-bit](https://robocup.bowdoin.edu/files/software/ext-nbites-linux32.tar.gz)/[64-bit](https://robocup.bowdoin.edu/files/software/ext-nbites-linux64.tar.gz)) and place it in your nbites folder. So find the .tar.gz file you just downloaded and run:

`$> tar -xvzf ext-nbites-linux-tar.gz`  
`$> mv ext ~/nbites/ext`  

or whatever the path is to your nbites folder.


## 4. Install other optional packages ##

Installing some of these optional packages will make other team members much happier when they use your machine to work on a project with you. You can install as many as you want at once by stringing their names together:

`sudo apt-get install package1 package2 package3`

Good things to have on your machine include:

* `emacs23`: The team's favorite text editor
* `gnome-do`: Application launcher similar to OSX's Spotlight
* `openssh-server`: Allows your computer to accept SSH clients (some security risk involved)
* `guake`: A persistent, Quake-style drop-down terminal window
* `compizconfig-settings-manager`: Complete control over the graphical appearance of the Ubuntu desktop
* `wireshark`: A network packet capture tool, the Swiss Army knife of solving network issues
* [Google Chrome](https://www.google.com/chrome/eula.html?platform=linux): A more efficient browser than Ubuntu's default Firefox



