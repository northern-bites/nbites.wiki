
Connecting to a robot over ethernet from Parallels has been an issue since Summer 2015. In order to connect to a robot over an ethernet cable, you would have to type 

```
konstantine@ubuntu: ssh nao@169.254.75.22
```
instead of 
```
konstantine@ubuntu: ssh nao@batman.local
```

In order for you to be able to connect to a robot over ethernet by just typing it's name you will need to edit your VM's hosts file. In case of Ubuntu, type into the terminal

```
sudo vim /etc/hosts
```
and copy & paste the following at the bottom of the file

```
#RoboCup
169.254.75.21 avril.local
169.254.75.18 ringo.local
169.254.75.22 batman.local
169.254.75.20 ozzy.local
169.254.75.17 zoe.local
169.254.75.20 beyonce.local
```

In case you want to add a robot not listed above, find out it's IP-address by typing the following into the terminal:
```
ifconfig
```
then add IP-address and robot's name to your VM's hosts file using the following format:
```
127.0.0.1 robotname.local
```