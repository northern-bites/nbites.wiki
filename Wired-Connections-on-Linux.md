We sometimes need to connect to a robot via ethernet straight from our computer to the robot. On Linux, you can create connections that the Nao will accept so you can install, ssh, and link with the QTool! 

##Usually
In the lab, just make sure your computer and the robot are both plugged into Ethernet. No setup or special connections are required.

##Manual IPv4 (Direct Connection)
This method is generally used to connect directly to the robot's head any time that isn't immediately after a reinstall. 
* Under Ubuntu's connections drop-down in the menu bar, navigate to "Edit Connections". 
* Create a new wired connection, and name it anything you want. 
* Leave all the settings default except on the "IPv4" tab. 
* Change the "Method" to "Manual"
* Click the "Add" button next to the Address box
* Set the "Address" to something in the 11.0.1.0-255 range
* Set the "Netmask" to 255.255.255.0
* Set the "Gateway" to 0.0.0.0
* Without leaving the "Gateway" box, click "Save" (removing focus from the box before saving will cause the connection to magically not be saved on some versions of Linux)
* Connect to the robot using this wired connection!  

You will need to make sure the utwired file on the robot is configured for this to work. See [[Wireless Config]].

##Link-Local
This method is only used to connect directly to the robot immediately after it is reinstalled/reset/updated. This method cooperates with the NAO's default `connman` network manager, but is useless after that system is replaced.

For once Aldebaran is really helpful! The following link will show you (with words and pictures!) exactly how to set up your very own link-local connection!

[Aldebaran's Page](http://www.aldebaran-robotics.com/documentation/nao/connectivity.html#opennao-local-link)

In case the link breaks, here's a break down of what you need to do:

1. Navigate to the `Edit Connections`
2. Add a new Wired Profile
3. Name it something cool like "NAOLink"
4. Go to the IPv4 and IPv6 tabs and change the `Method` field to `Link-Local Only`

To test, disconnect from your current wired profile, plug into a Nao, and select your new profile.