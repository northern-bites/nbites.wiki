## 1. Flash USB Key ##
Download the nao-flasher from [here](https://robocup.bowdoin.edu/files/software/nao/). Extract it; it doesn't matter where you put it. From [here](https://robocup.bowdoin.edu/files/software/nao/NaoQi/), choose the latest version of Naoqi and download the correct system image from that version's folder. If you are updating an old (V3) Nao, choose the geode-system-image. The V4 Naos require the atom-system-image. DO NOT extract this file; leave it archived.

Insert the USB stick, then go to the folder containing the flasher and run:

`$> sudo ./flasher`

Provide the path to the system image you downloaded (opennao-<geode/atom>-system-image... ) and to the USB stick (probably Kingmax 2GB...).

Nao V3: Select "Factory reset." 
Nao V4: DO NOT select "Factory reset." Not necessary and just takes a lot longer.

Click "Write" to run the flasher.

Note: The USB key won't mount if you've flashed a Nao v4 image to it. It will look empty... this is ok.


## 2. Boot Robot WITH USB KEY

Place the USB key in the robot's head. GOLD PRONGS ON THE STICK GO UP. 

Nao V3: Turn the robot on as usual.

Nao V4: Hold the chest button down for 5 seconds (it will turn blue) rather than the usual one push to turn the robot on. This signals that it should update. The update will occur during the boot. See [here](http://www.aldebaran-robotics.com/documentation/nao/led_messages.html#nao-manual-ears-on-upgrade) for an explanation of the ear lights.

Make sure to have the Nao plugged into the ethernet (using a link-local only connection) so that it will come up on the wired interface. Its IP should be nao.local.  

Nao V4: You can take the USB stick out after the robot has booted and says that the update was completed successfully. 

## 3. Download Files 
Use nbites/util/scripts/download-files.sh to download the audio files, libraries, and autoload.ini files needed for the Nao. It will place the libraries in nbites/lib/, the audio files in util/audio/, and the autoload files in util/config. Aka:

`$> ./download-files.sh <bowdoin-username>`

Note: You can skip downloading if you have already downloaded the files.

## 4. Run copy-files

Cd into the nbites/util/scripts directory and run: 

`$> ./copy-files.sh <robot IP> <username>`

This script will copy a bunch of important files into the home folder on the robot. *If you're setting up a brand-new Nao or doing a factory reset:* remember that the robot has just been flashed so its IP is nao.local (if it is plugged into ethernet). If you're just updating, then the hostname does not get overridden, so the IP will be `<robot-name>.local`. The username and password are the default at this point. 

## 5. Run setup-robot

SSH into the robot (still using the link-local only connection). Run `su` to become root (check the docs or ask about the password) and then run:

`$> ./setup-robot.sh <new hostname> <new-or-old>`  

(The second argument is new for V4 Naos and old for V3 Naos.)

This will move all of the files to their correct places, set up nbites system config, set the hostname, and give you a chance to set the password for the nao user. Please use the usual. It will tell you that you're providing a BAD PASSWORD, but this is ok. Ignore it.

## 6. Reboot

Reboot the robot just to make sure everything looks good. You should now be able to log in as usual, ie ssh nao@\<robot-name\> .local, using the normal password.

## 7. Networking

Because we no longer use the Nao's default `connman` networking manager, you will have to remove this service and add our own. While SSHed into the robot, become root with `su`. Remove the default service `connman` from the boot script by executing `rc-update delete connman boot`.

On your machine, `cd` to `/nbites/util/config`. You need to copy three files to the robot. Run the following:
`scp init.d/utwireless nao@<robotname>.local:/home/nao`

`scp init.d/utwired nao@<robotname>.local:/home/nao`

`scp wpa_supplicant.conf nao@<robotname>.local:/home/nao`

Back on the robot (while still root) cd to `/home/nao`, and put the three files we just copied in their proper, externally write-protected places:
`mv utwireless /etc/init.d/` 

`mv utwired /etd/init.d/` 

`mv wpa_supplicant.conf /etc/wpa_supplicant/` 

Now add these services to the boot order:
`cd /etc/init.d/` 

`rc-update add utwireless boot` 

`rc-update add utwired boot` 

Now reboot the robot!

## What This Accomplishes (Northern Bites Customizations)

The copy-files.sh script just copies all of the necessary robot files into the home folder.

setup-robot.sh does all of the real work. It needs to be run as root on the robot so that it can get into the robot's system files and also access the nao user's files... these are on separate partitions. 

First it makes an ~/nbites directory, with subdirectories audio, frames, and log, which will hold our libraries and python code, audio files, and logs. When we do `make install`, the code is configured to copy files into nbites/lib on the robot, so we need these folders set up. Also, some unnecessary folders that come on the robot are removed.

Audio files go into the nbites/audio directory. Note that we sometimes use these audio files, sometimes the files that come with Nao, and sometimes the Speech functionality. It would be nice to clean this up.

Some libraries that we need are not included on the robot; these include boost python and protobufs. We copy these into /usr/lib, and on Nao V3, we also put the improved camera driver into place. It's not needed on V4.

After moving these files, the script updates the hostname (saved in /etc/hostname) and adds some lines to the /etc/profile. These lines alias `naolog`  to `tail -f /home/nao/nbites/log/nblog` so that the output of our log file is displayed as the robot runs. We also unlimit the maximum size of core files here.

We have our own versions of some of the services scripts (for naoqi especially), so those get copied into /etc/init.d.

The autoload.ini files specify which modules are loaded by naoqi; we replace the given system one (/etc/naoqi/autoload.ini) and user one (~/naoqi/preferences/autoload.ini) so that Aldebaran modules that aren't needed or that interfere with our code aren't loaded and our own module is. See [this](http://www.aldebaran-robotics.com/documentation/dev/cpp/tutos/create_module.html#how-to-start-a-local-module). 

Finally, the script gives the user a chance to set the password for the robot.
