### Setting up a link
Connecting to a robot from your computer is very important. As of now we are only able to connect by plugging directly into the robot. To do that we need to create a new Network Connection. 

* Click on the wifi/ethernet symbol on the top bar and select Edit Connections
* Select the Wired tab and select add
* Type a Connection name (ie RoboLink etc)
* Select IPv4 Settings and change the method to Manual
* Select add and set the values as follows: Address - 11.0.1._ where _ is from 1-255, Netmask 255.255.255.0 and Gateway is 0.0.0.0
* Save and then select that connection

To test if the connection is working try pinging the robot

`ping wash.local`


If that works then you're good to try and connect.

### Connection via SSH

SSH or Secure SHell is a network protocol which allows data to be exchanged between two networked devices. simple use the command `ssh user@hostname` and then enter the password for that computer. You can use this to ssh into the robocup server, robots, or even other computers! 
`ssh username@robocup.bowdoin.edu`
`ssh nao@wash.local`

### Connection via QTools

To load the tools go to ~/nbites/src/qtool and type `make connect` or `make run`

Go to the Data Loader tab after loading the Connect Tool or Normal Tool. You need to find out the IP Address of the robot that you want to connect to, so while ssh'd into the robot use the `ifconfig` command to find its IP. Then enter the IP where it says 'Enter dotted IPv4 address' and then press Connect! It now should be streaming from the robot if you go to other tabs.

