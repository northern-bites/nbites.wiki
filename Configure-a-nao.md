## 1. Flash USB Key ##
Download the nao-flasher from [here](https://robocup.bowdoin.edu/files/software/nao/). Extract it; it doesn't matter where you put it. From [here](https://robocup.bowdoin.edu/files/software/nao/NaoQi/), choose the latest version of Naoqi and download the correct system image from that version's folder. If you are updating an old (V3) Nao, choose the geode-system-image. The V4 Naos require the atom-system-image. DO NOT extract this file; leave it archived.

Insert the USB stick, then go to the folder containing the flasher and run:

`$> sudo ./flasher`

Provide the path to the system image you downloaded (opennao-<geode/atom>-system-image... ) and to the USB stick (probably Kingmax 2GB...), select "Factory reset," and click "Write" to run the flasher.

## Nao V3 ONLY: 2. Fix Partitions ##
Sometimes flashing the stick will mess up the second partition on the robot's stick. After running the flasher, open GParted (or another partition editor) and unmount the partitions of the USB stick. You may have an error relating to the second partition, Opennao-data. Reformat this partition to ext3. There should be two ext3 partitions with no errors when this process is done.

Note: The USB key won't mount if you've flashed a Nao v4 image to it. It will look empty... this is ok.

## 3. Download Files 
Use nbites/util/scripts/download-files.sh to download the audio files, libraries, and autoload.ini files needed for the Nao. It will place the libraries in nbites/lib/, the audio files in util/audio/, and the autoload files in util/config.

Note: You can skip downloading if you have already downloaded the files.

## 4. Boot Robot WITH USB KEY

Place the USB key in the robot's head. GOLD PRONGS ON THE STICK GO UP. 

Nao V3: Turn the robot on as usual.

Nao V4: Hold the chest button down for 5 seconds (it will turn blue) rather than the usual one push to turn the robot on. This signals that it should update. The update will occur during the boot. See [here](http://www.aldebaran-robotics.com/documentation/nao/led_messages.html#nao-manual-ears-on-upgrade) for an explanation of the ear lights. *This takes forever.*

Make sure to have the Nao plugged into the ethernet so that it will come up on the wired interface. Its IP should be nao.local.  

## 4. Run copy-files

Cd into the nbites/util/scripts directory and run: 

`$> ./copy-files <robot IP> <username>`

This script will copy a bunch of important files into the home folder on the robot. Remember that the robot has just been flashed so its IP is nao.local (if it is plugged into ethernet). The username and password are the default at this point. 

## 5. Run setup-robot

SSH into the robot. Run `su` to become root (check the docs or ask about the password) and then run:

`$> ./setup-robot.sh <new hostname>`  

This will move all of the files to their correct places, set up nbites system config, set the hostname, and give you a chance to set the password for the nao user. Please use the usual. It will tell you that you're providing a BAD PASSWORD, but this is ok. Ignore it.

## 6. Reboot

Reboot the robot just to make sure everything looks good. You should now be able to log in as usual, ie ssh nao@\<robot-name\> .local, using the normal password.

## 7. Wireless (if necessary)

Go to the Network page of the web interface (ie type <robot-name>.local into the address bar of your browser). Put the robot on the right network. 



## What This Accomplishes (Northern Bites Customizations)

TODO: Lizzie needs to explain the new scripts.