### 1. Turn the robot on
Make sure it is connected to the internet by doing `ping <robot name>.local` (.campus if your computer is on wi-fi)

### 2. Compile your code
cd into `nbites/src/man` and type `make atom`. 
Most of the fields are correct already, but some need to be changed. Specifically, 

@PYTHON_PLAYER@: `pBrunswick`

@REMOTE_ADDRESS@: \<robot name\>.local (/.campus) (e.g. mal.local)

@ROBOT_NAME@: \<robot name\>

CMAKE_BUILD_TYPE: `release`

COLOR_TABLE: \<path to your color table file\> (usually in `../../data/tables`)

USE_MEMORY: `ON`


### 3. Install on to the robot
Run `make install -j4` replacing 4 with the number of threads you want to have it create.
This will take a while the first time you run it, but subsequent installs will be faster.
If you are experiencing problems, try running `make clean` to delete the saved settings.

### 4. Open the QTool to allow it to stream the log
cd into `nbites/src/qtool` and run `make run -j4`

### 5. SSH into the robot
Open a secure shell on the robot by running `ssh nao@<robot address>` (e.g. `ssh nao@mal.local`).

### 6. Restart the robot to run the code
In the shell, run `nao restart && naolog` (`naolog` will have the robot print output from behavior)
Once it has stopped printing, you know it is done restarting.

### 7. Switch the robot into playing state
The robot needs to switch states from initial → ready → set → playing, so press the chest button three times.
It should say "Chase normal" when it is in the correct state.

### 8. Take pictures
As soon as the robot enters the playing state, it will begin taking a log. Turn its head around to capture the desired area. Keep in mind the camera we are using (as of now) is the one on its chin. You should be able to see the log being streamed in the QTool.

### 9. Stop the robot
`nao stop` will stop the log. Any time the robot is sitting idle, remember to turn its stiffness's (?) off by hitting the chest button twice quickly.

### 10. Download the log file off the robot (?)
To transfer the log file to your computer, open a new terminal and run `scp -r nao@<robot IP>:naoqi/log <your logs folder>`. `scp` stands for secure copy, and the `-r` is the recursive option, meaning it will copy all files and folders included in the source folder. 