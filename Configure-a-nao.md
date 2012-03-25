## Old Naos: 1. Flash USB Key ##
Download the nao-flasher from [here](https://robocup.bowdoin.edu/files/software/nao/). Extract it; it doesn't matter where you put it. Also download the geode-system-image from the above link. DO NOT extract it.

Insert the USB stick, then go to the folder containing the flasher and run:

`$> sudo ./flasher`

Provide the path to the system image you downloaded (opennao-geode-system-image... ) and to the USB stick (probably Kingmax 2GB...), select "Factory reset," and run the flasher.

## Old Naos: 2. Fix Partitions ##
Sometimes flashing the stick will mess up the second partition on the robot's stick. After running the flasher, open GParted (or another partition editor) and unmount the partitions of the USB stick. You may have an error relating to the second partition, Opennao-data. Reformat this partition to ext3. There should be two ext3 partitions with no errors when this process is done.

## 3. Download Files 
Use nbites/util/scripts/download-files.sh to download the audio files and libraries needed for the Nao. It will place the libraries in nbites/lib/ and the audio files in util/audio/.

Note: You can skip downloading if you have already downloaded the files

## 4. Run setup-usb-key

Mount both partitions of the Nao's freshly flashed USB key and run the setup-usb-key script in scripts/. This will install some custom files and necessary libraries on the robot, tweak the hostname, and add a few bash aliases so that we may use the Nao as we always have.

So you should run 
 
`$> ./setup-usb-key <mount point> <hostname>`
  
where <mount point> is the mount point of the root partition given in GParted (under Linux, eg. /media/42424242-1120-1120-1120-424242424242/)
The hostname passed to the robot should be the name of the robot in lowercase (e.g. spock).  

When this is done, unmount the stick again. 

## 5. Boot Robot with Key

Place the USB key in the robot's head and turn the robot on. Make sure to have the Nao plugged into the ethernet so that it will come up on the wired interface. Its IP should be [hostname].local.  

If the robot doesn't start talking after it boots, ssh into the robot (remember that the password is the default still) and run naoqi (ie type `naoqi` **not** `nao restart`). *MAKE SURE* it goes through its wake-up routine since this is important for calibration.

## 6. Run setup-home-folder

Run, in util/scripts  

`$> ./setup-home-folder <robot IP> <username>`  

using the IP of the robot (ie [hostname].local), and its username (ie nao) to setup the necessary directories and files in /home/nao/ on the robot. Its default password should be nao.

## 7. Change Password

This can be done through the web interface (type the robot's IP into the address bar of your browser and go to the Settings page) or by ssh-ing into the robot and running the command:

`$> passwd`  

## 8. Wireless

Go to the Network page of the web interface. Put the robot on the right network. 

## 9. Double Check

Turn the robot off and then back on to make sure everything runs properly. 

## What This Accomplishes (Northern Bites Customizations)

These are the jobs which are completed by the scripts listed above.

This following nao init setup is achieved by the setup-usb-key script, but we keep the explanation of why we use it here for posterity.

With the move to the new naoqi, we have to hack things a bit to make logging occur how we like it. That's why we overwrite the original nao script with our own version, and also we want to modify the default init scripts for some other daemons (like disabling the ftp server and enabling core-dumps). To see what files change look into /util/config/etc since that's the folder that we copy over the original etc folder on the robot.
  
We also add these line to the robot's /etc/profile to get naolog to work

`$> alias naolog='tail -f /home/nao/naoqi/log/naoqi.log'`  
`$> alias nao='/etc/init.d/naoqi'`  

The setup-home-folder script then creates the folder structure we need in the /home/nao folder of the robot (which coincides with the second partition on the robot).

**Done!**

Now you can install to the robot and run naoqi by calling

`$> nao restart && naolog`  

to restart naoqi and start logging it.