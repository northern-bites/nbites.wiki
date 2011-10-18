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

Currently you will get the error cp: cannot stat '../config/naoqi.nbites': No such file or directory. You can ignore this.  

When this is done, unmount the stick again. 

## 5. Boot Robot with Key

Place the USB key in the robot's head and turn the robot on. Make sure to have the Nao plugged into the ethernet so that it will come up on the wired interface. Its IP should be [hostname].local.  

If the robot doesn't start talking after it boots, ssh into the robot (remember that the password is the default still) and run naoqi. *MAKE SURE* it goes through its wake-up routine since this is important for calibration.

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

This following nao init setup is achieved by the script, but we keep the explanation of why we use it here for posterity.

With the move to the new naoqi, we have to hack things a bit to make logging occur how we like it. Use scp to put the Northern Bites-formatted naoqi init script in /etc/init.d and then move the default naoqi to naoqi.dist. Then make a symlink to our version named naoqi.

`$> scp [path/to/naoqi.nbites] nao@[robot address]:~/.`  
`$> ssh nao@[robot address]`  
`$> su`  
`$> mv /home/nao/naoqi.nbites /etc/init.d/.`  
`$> cd /etc/init.d`  
`$> mv naoqi naoqi.dist`  
`$> ln -s naoqi.nbites naoqi`
  
Add these line to your /etc/profile to get naolog to work

`$> alias naolog='tail -f /home/nao/naoqi/log/naoqi.log'`  
`$> alias nao='/etc/init.d/naoqi'`  

**Done!**

Now you can install to the robot and run naoqi by calling

`$> nao restart && naolog`  

to restart naoqi and start logging it.