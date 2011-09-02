## 1. Flash USB Key ##
* Download Aldebaran image from [here](http://users.aldebaran-robotics.com/index.php?option=com_content&view=article&id=5&Itemid=17) (requires RoboCup login). The ext3 image is compressed and should stay compressed. When you install it **DO NOT EXTRACT THE FILE FROM THE gzip ARCHIVE.**

* Aldebaran includes a script to install to the key, located in a different place depending on your OS.
### Windows ###
Locate the executable at \Program Files\Aldebaran\SDK xxx\bin\Flasher.exe. Make sure you have the stick inserted and the image file (e.g. nao-system-image-robocup-1.10.10.gz) in the same folder as the program, then run the program. Ta-dah!
### Linux ###
Use the SDK/bin/flash-usbstick script to flash the stick. Run the script as following

    `sudo ./flash-usbstick -d <device> <path/to/nao-system-image-robocup-1.10.10.gz>`

    where <device> should be replaced with the device the usb stick is plugged into (ie. sdb, sdc, etc.) and         <path/to/nao-system-robocup-1.10.10.gz> can be replaced with the path to your image filename (without the     carrots of course).
