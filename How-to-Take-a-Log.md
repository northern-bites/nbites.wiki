### 1. Connect to a Robot
Turn on the robot you want to use and make sure you are connected to it. See [[Connecting to a Robot]]

### 2. Compile your code
cd into `nbites/src/man` and type `make cross`. 
Most of the fields are correct already, but some need to be changed. Specifically, 

@PYTHON_PLAYER@: `pSnapshot' is the behavior that is used for taking pictures. 'pBrunswick' is normally used to do other kinds of logging (e.g. loc).

@REMOTE_ADDRESS@: \<robot name\> if you are using a wireless connection (e.g. mal) or \<robot name\>.local if you are using a wired connection (e.g. mal.local)

CMAKE_BUILD_TYPE: `release`

COLOR_TABLE: \<path to your color table file\> (usually in `../../data/tables`)

USE_LOGGING: Turn on logging to enable logging! Once USE_LOGGING is on press `c` (for configure) and then can choose which kind of logging you want the robot to do  (e.g. LOG_IMAGES logs images, LOG_VISION logs vision data, etc.)

LOG_SYNC: If you are logging images AND vision, you need to turn on LOG_SYNC! Because of the relative slowness of writing an entire image to a file, we cannot log images at 60 frames per second. We can log vision data at 60 frames per second. LOG_SYNC logs vision data at the same rate that we log images at, so that the two are synced up when debugging in the tool!

After you've set all of the compile options type `g` to exit and generate the make files which will govern the compilation of our code.

### 3. Install on to the robot
Run `make install`. Usually you will want to add `-j` to make it go faster (or `-j<number of threads>`).
This will take a while the first time you run it, but subsequent installs will be faster.
If you are experiencing problems, try running `make clean` to delete the saved settings.

### 4. SSH into the robot
Open a secure shell on the robot by running `ssh nao@<robot address>` (e.g. `ssh nao@mal`).

### 5. Restart the robot to run the code
In the shell, run `nao restart && naolog` (`naolog` will have the robot print output from behavior)
Once it has stopped printing, you know it is done restarting. Make sure the robot is sitting down before you restart, because it will fall down if you restart while the robot is standing!

### 6. Switch the robot into playing state
The robot needs to switch states from initial → ready → set → playing, so press the chest button three times.
It should say 'GAME_PLAYING' when it is in the correct state. The chest button should be green. If you are using the pSnapshot behavior, press the button one more time if you want the head to pan back and forth.
Also make sure you kill stiffnesses by tapping the chest button twice when you are not actively running the robot around.

### 7. Copy the logs from the robot to your computer
When finished taking logs, the logs are in ~/nbites/log. Copy the logs from the robot to your actual computer with scp. Here is information on how to use the scp utility: http://www.hypexr.org/linux_scp_help.php
The preferred location for logs is in the nbites/data/logs directory with a sub-directory named for the robot.

### 8. Upload to our server
If you want to make the log available to the team, cd into the data/logs/ directory. Run `./sync up folderName/` and the script will take care of the rest. In order to get someone's logs, run the script `./sync down folderName/`. Both scripts will prompt you for your Bowdoin username and password.

### 9. Done!