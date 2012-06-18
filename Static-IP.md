At competition, we are assigned static IPs for our robots. To configure the Nao to use a static IP, first connect to the robot via [local link](https://github.com/northern-bites/nbites/wiki/Link-Local-on-Linux).

Log into the robot's web configuration page (robotname.local in your web browser). After entering username/password info, go to the Networks tab and select the network the Nao will be playing on.

Connect to the network first using DHCP. Once you have a connection, select the "static" radio button and enter the desired static IP address along with the netmask, gateway and nameserver from the DHCP tab. Click "send", then disconnect and reconnect to the robot to make sure your changes were applied. Test them via a ping to the static IP address.