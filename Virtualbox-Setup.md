First, you need to install the VirtualBox client for your OS, along with the "VirtualBox Extension Pack." (Located right below the main VirtualBox download link). The download link is [here](http://www.virtualbox.org/wiki/Downloads).

Run VirtualBox and go to Preferences/Extensions and install the Extension Pack you downloaded in the last step.

Next, download the most current disk image from our server, [here](https://robocup.bowdoin.edu/files/software/virtualbox/).

The .ova file you download from the server is actually a .tar file with three files inside it. So, open your Terminal, cd to the folder containing the .ova and run:

`$> tar -xf <virtualbox-image>.ova`

This will drop the VM image (.ovf), the virtual hard disk (.vmdk) and the Manifest (.mf) file.

You should now be able to double click the .ovf and launch your brand new VM!

(If this doesn't work, run VirtualBox, go to File -> Import appliance and select the .ovf file. Now you're done!)

That's it!

The image contains all the software you need to start working, including a configured emacs instance. Once you start it up, you'll need to configure Git. Instructions for that are inside the image, to find them:

(within the Linux desktop) Click on Applications -> Accessories -> Tomboy

**Note:** When setting up your github public key, you may need to run

`$> ssh-add`

after you put the public key on github.

* Nathan prefers using "Seamless mode" to easily have Linux/Mac applications open next to each other but feel free to do whatever you like best.