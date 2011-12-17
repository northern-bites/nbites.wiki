This is a project worked on by Alex Lucyk, Eddie van der Kloot, and Johnny Coster, which uses the Kinect to view the field and determine the location (via field coordinates) of the ball and robots.  This will allow us to test the robots' localization accuracy by comparing where they believe they are (and the ball is) with what the Kinect ground truth detection system says they are.

To set up this system with the Kinects we used instructions and code from the University of Texas at Austin.  Their paper on this system, [A Low Cost Ground Truth Detection System for Robocup using the Kinect](http://www.cs.utexas.edu/~pstone/Papers/bib2html-links/LNAI11-piyush.pdf), is helpful towards understanding the concepts behind this project.  We also used instructions and documentation from the project's [Wiki](http://www.ros.org/wiki/austinvilla).

## 1. Installation
* Download ROS Diamondback (the desktop-full install) from [here](http://www.ros.org/wiki/diamondback/Installation/Ubuntu).
* Install the following additional packages. <br/>
`sudo apt-get install ros-diamondback-perception-pcl-addons ros-diamondback-openni-kinect`
* Download the eros package, which color_table has dependency on.
<pre>`cd
mkdir kinect-stuff
cd ~/kinect-stuff
svn co https://code.ros.org/svn/eros/tags/diamondback eros`</pre>
* Download the source code for the austinvilla stack (this will take a while).
<pre>`cd ~/kinect-stuff
svn co https://utexas-ros-pkg.googlecode.com/svn/trunk/stacks/austinvilla austinvilla`</pre>
*  Update your ~/.bashrc file with the locations of these 2 stacks by adding these lines after the original line added during the ROS installation.
<pre>`source /opt/ros/diamondback/setup.bash
export ROS_PACKAGE_PATH=${ROS_PACKAGE_PATH}:~/kinect-stuff/eros:~/kinect-stuff/austinvilla`</pre>
Remember to call source ~/.bashrc for ros to index the stacks in the current terminal window.
* Now you should be able to build the packages. Install any remaining system dependencies and then call rosmake.
<pre>`rosdep install austinvilla
rosmake austinvilla`</pre>

## 2. Setting up the Kinects
We decided to use two Kinects to view the entire field, one for each half.  They were mounted about 3 meters above the sideline on opposite walls at around the midpoint of their respective halves. Combined, they can view all L-corners, T-corners, and field crosses (with overlap in the middle) with the exception of the L-corners closest to them (perhaps this can be improved by adjusting their positions or orientations).

You can launch the calibrate node and adjust the Kinect until you're viewing the field as desired. <br />
`roslaunch ground_truth calibrate.launch`

## 3. The Color Table
### 3.1 Getting a bag file
* Launch the openni_kinect driver. <br />
`roslaunch openni_camera openni_node.launch`
* Verify that the kinect is publishing an image by run the following command in a separate tab. <br />
`rosrun image_view image_view image:=/camera/rgb/image_color`
* Ensure that the kinect is pointing at some appropriate colors that you want to segment. Run the following command in a separate tab to record the bag file. <br />
`rosbag record /camera/rgb/image_color`

### 3.2 Constructing the color lookup table
* Launch the tool. <br />
`rosrun color_table color_table` <br />
NOTE: if you get a seg fault when launching the tool, just keep trying.  It'll work eventually.
* Open a bag file (Ctrl + O).
* The default color table will automatically load. Use the classification window to adjust the color table (similar to the qtool) then save when finished.

## 4. Calibrate the Kinect
* Launch the Kinect driver. <br />
`roslaunch openni_camera openni_node.launch`
* Launch the calibrate node. <br />
`roslaunch ground_truth calibrate.launch`
* Follow the instructions on the bottom of the pointcloud visualizer screen.  The calibration process is laid out below:
  * Click on 5 arbitrary points on the field (_click on the image, not the pointcloud_).  This will help the Kinect distinguish between the field and other objects in the image.
  * A separate small window will show a picture of the field (including the blue and yellow goals).  You will next go around clicking on every visible L-corner, T-corner, and field cross in the image in a particular order.  A black dot in the smaller screen will denote which point on the field (corner) to click on next.  Left click that point and then right click to move the black dot to the next spot.  Ctrl + Right Click to move the black dot back and re-click that spot on the field.  If the black dot is on a point on the field not visible by the Kinect being calibrated, just skip that point by right clicking.
  * Once all these landmarks have been clicked, a 3D pointcloud representation of the section of the fiend that's visible will appear (very cool).  The origin of the set of axis that appears denotes where the Kinect believes the center of the field is.  Repeat this calibration process until the origin and actual field center reasonably match up.

## 5. Robot and Ball Detection
### 5.1 Running the detect node
* Launch the Kinect driver. <br />
`roslaunch openni_camera openni_node.launch`
* Launch the detect node. <br />
`roslaunch ground_truth detect.launch` <br />
You should see a 3D representation of the field with any balls and robots shown. Pretty frickin cool.

### 5.2 Obtaining coordinates of objects
The code as it came did not print out the coordinates of the detected objects so this is where we had to add code of our own.  We modified the file ../austinvilla/ground_truth/src/nodes/detect.cc.  Download our modified version of detect.cc [here](URL) and replace the original with it.

With our new code, the exact location of any robots or balls detected are written to the file ~/.ros/<filename> every X seconds in the format: <br />
<pre>`Robot/Ball <robot/ball's #> at location <x coordiate, y coordinate>
<timestamp>`</pre> <br />
The pointcloud views the center of the field as (0,0) yet our C++ code considers a particular corner (0,0) when the robots are localizing themselves.  Therefore, we converted the coordinate system of the Kinect (through a simple mathematical transformation) to an origin at the respective corner.  This way, it will be easy to compare the Kinect's output of a robot's location with the robot's belief of it's location.
