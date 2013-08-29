If anyone else looks at this, know that it is a work in progress. I'm realizing that theoretically, we shouldn't need a chroot. I'm not sure why our dependencies were so fucked up before, but everything needed to cross-compile for the robot is found in the atomtoolchain. The only things preventing a 64-bit machine from running code just like a 32-bit machine are, in theory:  

*Protobuf compilation seems to happen with the native compiler. I set that up, but I don't remember what I did (haha). I believe this can easily be fixed.  

*The tool runs the assembly code for image segmentation (anything else?). If we have comparable C++ code that can be ifdeffed in and out, that won't be a problem anymore.

Clearly making me graduate has not made me stop tinkering with this code base. I'm going to see if I can fix the above issues because I want this to work on my sexy new 64-bit Ubuntu installation. Until then, the chroot setup is working for the tool...

### Set Up a 32-bit chroot Jail ##

This is basically taken from [here](https://help.ubuntu.com/community/DebootstrapChroot), but what follows is the clearest summary I can provide.

* Install debootstrap and schroot packages:  
`sudo apt-get install debootstrap schroot`

* Set up a .conf file for your chroot. Here we're assuming you're using Ubuntu 13.04 (raring), so substitute in the name of whichever version you're actually using:  
`sudo nano /etc/schroot/chroot.d/raring_i386.conf`  
And paste in:
[raring_i386]  
description=Ubuntu 13.04 Raring for i386  
directory=/srv/chroot/raring_i386  
personality=linux32  
root-users=your_username  
type=directory  
users=your_username
Make sure all lines start in the 1st column; sub in the correct Ubuntu version and username.

* Actually make the chroot. Run:  
`sudo mkdir -p /srv/chroot/raring_i386`  
`sudo debootstrap --variant=buildd --arch=i386 raring /srv/chroot/raring_i386 http://archive.ubuntu.com/ubuntu/`

* Check that this worked:  
`schroot -l` should list raring_i386.
`schroot -c raring_i386` puts you into the chroot environment. Poke around; check that it's actually 32-bit if you want.

* Clone nbites:  
`git clone https://github.com/northern-bites/nbites.git` or your nbites repo, as usual.

* Switch into the chroot and set up stuff:  
`schroot -c raring_i386`  
`sudo apt-get install build-essential cmake git-core python2.7-dev emacs cmake-curses-gui ccache aptitude
qt4-dev-tools python-pyparsing libboost-dev`  
*Note*: If some of these packages don't exist, you can find .deb files for them and install them with dpkg. I had to do this for ccmake, weirdly.

As of now, you annoyingly need to change a bit of code for this setup to run the full tool. Two things must be done:  
1. #include <fcntl.h> in LogModule.h
2. Add -pthread to the CMAKE_C_FLAGS and CMAKE_CXX_FLAGS.  

You should now be able to run the tool. One thing: since the tool is a graphical application, the chroot needs to have an X server to show it with. So, in your chroot, run:  
`export DISPLAY=:0.0`  

Now, the actual running of the tool. Still in your chroot, do the usual build-protobuf setup, ie  
`make config`  
Change BUILD_PROTOBUF to true.
`make` (It will probably fail)  
`make clean`  
`make -j tool`

Voila. It's not beautiful, since the connection to your computer's window display stuff is a bit sketchy, but it's running!
