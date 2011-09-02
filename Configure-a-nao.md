## 1. Flash USB Key ##
* Download Aldebaran image from here (requires RoboCup login). The ext3 image is compressed and should stay compressed. When you install it DO NOT EXTRACT THE FILE FROM THE gzip ARCHIVE.

* Aldebaran includes a script to install to the key, located in a different place depending on your OS.
### Windows ###
Locate the executable at \Program Files\Aldebaran\SDK xxx\bin\Flasher.exe. Make sure you have the stick inserted and the image file (e.g. nao-system-image-robocup-1.10.10.gz) in the same folder as the program, then run the program. Ta-dah!
### Linux###
Use the SDK/bin/flash-usbstick script to flash the stick. Run the script as following

    `sudo ./flash-usbstick -d <device> <path/to/nao-system-image-robocup-1.10.10.gz>`

    where should be replaced with the device the usb stick is plugged into (ie. sdb, sdc, etc.) and can be replaced with the path to your image filename (without the carrots of course).

## 2. Fix Partitions ##
Sometimes flashing the stick will mess up the second partition on the robot's stick. Using GParted (under Linux) or another Partition Editor, ensure that there is one ext3 and one ext2 partition on the stick. The first partition is the root, and the second one is the /home/nao/ directory. If the second is unreadable, simply reformat it to ext2.

## 3. Download Files 
Use nbites/util/scripts/download-files.sh to download the audio files and libraries needed for the Nao. It will place the libraries in nbites/lib/ and the audio files in util/audio/.

Note: You can skip downloading if you have already downloaded the files

## 4. Run setup-usb-key

Mount both partitions of the Nao's freshly flashed USB key and run the setup-usb-key script in scripts/. This will install some custom files and necessary libraries on the robot, tweak the hostname, and add a few bash aliases so that we may use the Nao as we always have.

So you should run 
 
`./setup-usb-key <mount point> <hostname>`
  
where <mount point> is the mount point of the root partition given in GParted (under Linux, eg. /media/42424242-1120-1120-1120-424242424242/)
The hostname passed to the robot should be the name of the robot in lowercase (e.g. spock).

## 5. Boot Robot with Key

Place the USB key in the robot's head and turn the robot on. Make sure to have the Nao plugged into the ethernet so that it will come up on the wired interface. Its IP should be [hostname].local.
