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

You should now be able to run the tool. One thing: since the tool is a graphical application, the chroot needs to have an X server to show it with. So, in your chroot, run:  
`export DISPLAY=:0.0`  

Now, the tool. Still in your chroot, do the usual build-protobuf setup, ie  
`make config`  
Change BUILD_PROTOBUF to true.
`make` (It will probably fail)  
`make clean`  
`make -j tool` <<-- Work in progress! The calibrate tool will run at this point, but the full tool has linker errors. Still fixing.
