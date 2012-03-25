## Old Naos: 1. Flash USB Key ##
Download the nao-flasher from [here](https://robocup.bowdoin.edu/files/software/nao/). Extract it; it doesn't matter where you put it. Also download the geode-system-image from the above link. DO NOT extract it.

Insert the USB stick, then go to the folder containing the flasher and run:

`$> sudo ./flasher`

Provide the path to the system image you downloaded (opennao-geode-system-image... ) and to the USB stick (probably Kingmax 2GB...), select "Factory reset," and click "Write" to run the flasher.

## Old Naos: 2. Fix Partitions ##
Sometimes flashing the stick will mess up the second partition on the robot's stick. After running the flasher, open GParted (or another partition editor) and unmount the partitions of the USB stick. You may have an error relating to the second partition, Opennao-data. Reformat this partition to ext3. There should be two ext3 partitions with no errors when this process is done.

## 3. Download Files 
Use nbites/util/scripts/download-files.sh to download the audio files, libraries, and autoload.ini files needed for the Nao. It will place the libraries in nbites/lib/, the audio files in util/audio/, and the autoload files in util/config.

Note: You can skip downloading if you have already downloaded the files

## 4. Boot Robot (Old Naos: With New USB Key)

Old Naos: Place the USB key in the robot's head. GOLD PRONGS ON THE STICK GO UP. 

Turn the robot on. Make sure to have the Nao plugged into the ethernet so that it will come up on the wired interface. Its IP should be nao.local.  

## 4. Run copy-files

Cd into the nbites/util/scripts directory and run: 

`$> ./copy-files <robot IP> <username>`

This script will copy a bunch of important files into the home folder on the robot. Remember that the robot has just been flashed so its IP is nao.local (if it is plugged into ethernet). The username and password are the default at this point. 

## 5. Run setup-robot

SSH into the robot. Run `su` to become root and then run:

`$> ./setup-robot.sh <new hostname>`  

This will move all of the files to their correct places, set up nbites system config, set the hostname, and give you a chance to set the password for the nao user. Please use the usual. It will tell you that you're providing a BAD PASSWORD, but this is ok. Ignore it.

## 6. Reboot

Reboot the robot just to make sure everything looks good. You should now be able to log in as usual, ie ssh nao@<robot name>.local, using the normal password.

## 8. Wireless

Go to the Network page of the web interface. Put the robot on the right network. 

## 9. Double Check

Turn the robot off and then back on to make sure everything runs properly. 

## What This Accomplishes (Northern Bites Customizations)

TODO: Lizzie needs to explain the new scripts.