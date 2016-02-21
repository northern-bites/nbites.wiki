### 1. Connect to a Robot
Turn on the robot you want to use and make sure you are connected to it. See [[Connecting to a Robot]]

### 2. Compile your code
cd into `nbites/src/man` and type `make cross`. 
Most of the fields are correct already, but some need to be changed. Specifically, 

**@PYTHON_PLAYER@:** `pSnapshot' is the behavior that is used for taking pictures. 'pBrunswick' is normally used to do other kinds of logging (e.g. loc).

**@REMOTE_ADDRESS@:** \<robot name\> if you are using a wireless connection (e.g. mal) or \<robot name\>.local if you are using a wired connection (e.g. mal.local)

**BUILD_PROTOBUF:** `off`

**CMAKE_BUILD_TYPE:** `release`

**USE_LOGGING:** Turn this on! impt

After you've set all of the compile options type `c` to configure and `g` to exit and generate the make files which will govern the compilation of our code.

### 3. Install on to the robot
Run `make install`. Usually you will want to add `-j` to make it go faster (or `-j<number of threads>`).
This will take a while the first time you run it, but subsequent installs will be faster.
If you are experiencing problems, try running `make clean` to delete the saved settings.

### 4. SSH into the robot
Open a secure shell on the robot by running `ssh nao@<robot address>` (e.g. `ssh nao@mal`).

### 5. Restart the robot to run the code
In the shell, run `man restart && naolog` (`naolog` will have the robot print output from behavior)
Once it has stopped printing, you know it is done restarting. Make sure the robot is sitting down before you restart, because it will fall down if you restart while the robot is standing!

### 6. Switch the robot into playing state
The robot needs to switch states from initial → ready → set → playing, so press the chest button three times.
It should say 'GAME_PLAYING' when it is in the correct state. The chest button should be green. If you are using the pSnapshot behavior, press the button one more time if you want the head to pan back and forth.
Also make sure you kill stiffnesses by tapping the chest button twice when you are not actively running the robot around.

### 7. Make a folder for your logs
Make a new folder in the logs directory to save your logs to. The preferred location for logs is in the `nbites/data/logs` directory with a sub-directory named for the robot, and then an additional directory for each log you take. To do this easily through the terminal: `cd` to `nbites/data/logs` and use the command `mkdir [robot-name]`. Then, within that folder make another directory with `mkdir [insert-your-descriptive-log-name-here]`. You can also type your descriptive log name directly into the tool and it will automatically create a folder if none already exists.

### 8. Open and configure the tool
In another terminal window or tab, `cd` to the `nbites/src/nbtool` directory and run the command `./RUNnbtool` to start the java tool. 

In the furthest left sidebar: under "directory", select "choose" and navigate to the log directory you just created. Under "robot", enter the robot name in the text box. If you want to save the logs (ie, you are not just trying to stream but want to keep the logs in your folder) select "save streamed logs to disk". 

Feel free to adjust write and keep fraction to what you see fit, or to leave them at their defaults, they correspond to what fraction of logs taken are either kept locally in this tool session or else saved to the folder; can be useful if you are logging for a log time but otherwise not hugely relevant. 

Click connect to connect to the robot. 

If all goes well, under the "control" section the logging flags should appear. Select "tripoint" to log images. To enable streaming (you should try this, it is cool) select the box labelled "stream logs containing []" that is to the right of control at the bottom of the window. (It should default to TOP, meaning top camera pictures, which is likely what you want, but feel free to mess around and see what changing this does.)

You are logging!

### 8. Upload to our server
If you want to make the log available to the team, cd into the data/logs/ directory. Run `./sync up folderName/` and the script will take care of the rest. In order to get someone's logs, run the script `./sync down folderName/`. Both scripts will prompt you for your Bowdoin username and password.

### 9. Done!