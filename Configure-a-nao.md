## 1. Flash USB Key ##
* Download Aldebaran image from [here](https://robocup.bowdoin.edu/files/software/nao/NaoQi/1.10.44/nao-system-image-robocup-1.10.44.gz) (requires RoboCup login). The ext3 image is compressed and should stay compressed. When you install it DO NOT EXTRACT THE FILE FROM THE gzip ARCHIVE.

* Aldebaran includes a script to install to the key, located in a different place depending on your OS.
    ### Linux###
    Use the SDK-folder/bin/flash-usbstick script to flash the stick. Or optionally, copy nbites/util/script/flash-usbkey to SDK-folder/bin (this will overwrite the old flash-usbkey that Aldebaran provides and makes the flashing faster. Either way, first unmount both partitions of the stick:  

    `$> umount /dev/sdb1`  
    `$> umount /dev/sdb2`  
    if the stick is sdb. Make sure you get this name right. 

    Then run the script as following

    `$> sudo ./flash-usbstick -d <device> <path/to/nao-system-image-robocup-1.10.10.gz>`

    where should be replaced with the device the usb stick is plugged into (ie. sdb, sdc, etc.) and can be replaced with the path to your image filename (without the carrots of course).
    ### Windows (if you need this for some reason) ###
    Locate the executable at \Program Files\Aldebaran\SDK xxx\bin\Flasher.exe. Make sure you have the stick inserted and the image file (e.g. nao-system-image-robocup-1.10.10.gz) in the same folder as the program, then run the program. Ta-dah!

## 2. Fix Partitions ##
Sometimes flashing the stick will mess up the second partition on the robot's stick. Using GParted (under Linux) or another Partition Editor, ensure that there is one ext3 and one ext2 partition on the stick. The first partition is the root, and the second one is the /home/nao/ directory. If the second is unreadable, simply reformat it to ext2.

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