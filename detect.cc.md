<pre>/**
 * \file  detect.cc
 * \brief Performs the ground truth detection
 *
 * This ROS node detects the ground truth locations of the ball and the robots
 * on the field. It uses the collected calibration info as well as the color
 * table
 *
 * \author  Piyush Khandelwal (piyushk), piyushk@cs.utexas.edu
 * Copyright (C) 2011, The University of Texas at Austin, Piyush Khandelwal
 *
 * License: Modified BSD License
 *
 * $ Id: 08/10/2011 12:48:11 PM piyushk $
 */

#include &lt;ros/ros.h&gt;
#include &lt;image_transport/image_transport.h&gt;
#include &lt;image_geometry/pinhole_camera_model.h&gt;

#include &lt;boost/thread/mutex.hpp&gt;
#include &lt;boost/lexical_cast.hpp&gt;

#include &lt;pcl/point_types.h&gt;
#include &lt;pcl_visualization/pcl_visualizer.h&gt;
#include &lt;pcl/registration/transforms.h&gt;
#include &lt;pcl/filters/extract_indices.h&gt;
#include &lt;pcl/segmentation/extract_clusters.h&gt;
#include &lt;terminal_tools/parse.h&gt;

#include &lt;Eigen/Core&gt;

#include &lt;color_table/common.h&gt;
#include &lt;ground_truth/field_provider.h&gt;

//#NBites
#include &lt;iostream&gt;
#include &lt;fstream&gt;

/* Display modes */
#define FULL 1
#define RELEVANT 2

//#NBites
#define FIELD_LENGTH 6.00
#define FIELD_WIDTH 4.00
#define MAX_FILENAME_LENGTH 33

//#NBites
char ballLogFilename[MAX_FILENAME_LENGTH + 1] = "\0";
char robotLogFilename[MAX_FILENAME_LENGTH + 1] = "\0";

using namespace color_table;

namespace {
  sensor_msgs::PointCloud2ConstPtr cloudPtr, oldCloudPtr;
  boost::mutex mCloud;
  pcl_visualization::PointCloudColorHandler&lt;pcl::PointXYZRGB&gt;::Ptr colorHandler;
  pcl_visualization::PointCloudGeometryHandler&lt;pcl::PointXYZRGB&gt;::Ptr geometryHandler;

  std::string calibFile;
  std::string colorTableFile;
  std::string logFile;
  Eigen::Affine3f transformMatrix;

  int qSize;
  std::string cloudTopic;
  int mode;

  unsigned int numRobotsDisplayed = 0;
  unsigned int numBallsDisplayed = 0;

  ColorTable colorTable;
} 

/**
 * \brief  Loads color table from file into array 
 */
void loadColorTable() {
  FILE* f = fopen(colorTableFile.c_str(), "rb");
  size_t size = fread(colorTable, 128*128*128, 1, f);
  size = size; // remove warning
  fclose(f);
}

/**
 * \brief  Helper function to return time in seconds with micro-second precision 
 */
double getSystemTime() {
  // set time
  struct timezone tz;
  timeval timeT;
  gettimeofday(&timeT, &tz);
  return timeT.tv_sec + (timeT.tv_usec / 1000000.0);
}

/**
 * /brief Helper function for attaching a unique id to a string.
 * /return the string with the unique identifier
 */
inline std::string getUniqueName(const std::string &baseName, int uniqueId) {
  return baseName + boost::lexical_cast&lt;std::string&gt;(uniqueId);
}

//#NBites
// Helper function to translate the origin from the center of the field 
// (the coordinate system used by ROS) to the corner closest to the right-
// hand goalpost of the blue goal (the system used by NBites).
pcl::PointXYZ translateOrigin(pcl::PointXYZ point)
{
  pcl::PointXYZ newPoint;

  newPoint.x = point.x + (FIELD_LENGTH/2.0);
  newPoint.y = point.y + (FIELD_WIDTH/2.0);

  return newPoint;
} 

//#NBites
// Helper method which converts the input int to a string
void itoa(int i, char *a)
{
  sprintf(a, "%d", i);
  return; 
}

//#NBites
// Helper method which appends the input date to the input string 
// in this formate: -YYYY-MM-DD-HH:MM:SS
void appendDateToString(char *string, tm *date)
{
  char year[4];
  itoa(date-&gt;tm_year + 1900, year);
  strcat(string, "-");
  strcat(string, year);

  char month[2];
  itoa((date-&gt;tm_mon + 1), month);
  strcat(string, "-");
  strcat(string, month);

  char day[2];
  itoa((date-&gt;tm_mday), day);
  strcat(string, "-");
  strcat(string, day);

  char hour[2];
  itoa((date-&gt;tm_hour), hour);
  strcat(string, "-");
  strcat(string, hour);

  char minute[2];
  itoa((date-&gt;tm_min), minute);
  strcat(string, ":");
  strcat(string, minute);

  char second[2];
  itoa((date-&gt;tm_sec), second);
  strcat(string, ":");
  strcat(string, second);
}

/**
 * \brief  Function to detect the ball given the transformed point cloud from the kinect
 * \param cloudIn The transformed point cloud from the Kinect
 * \param ballPositions The detected ball positions (can be more than 1)
 * \param cloudOut The clusters contributing to the detected balls
 */
void detectBall(pcl::PointCloud&lt;pcl::PointXYZRGB&gt;::Ptr cloudIn, std::vector&lt;pcl::PointXYZ&gt; &ballPositions, pcl::PointCloud&lt;pcl::PointXYZRGB&gt;::Ptr cloudOut) {
  pcl::PointIndices inliers;

  ballPositions.clear();

  for (unsigned int i = 0; i &lt; cloudIn-&gt;points.size(); i++) {
    pcl::PointXYZRGB *pt = &cloudIn-&gt;points[i];
    int rgb = *reinterpret_cast&lt;int*&gt;(&pt-&gt;rgb);
    int r = ((rgb &gt;&gt; 16) & 0xff);
    int g = ((rgb &gt;&gt; 8) & 0xff);
    int b = (rgb & 0xff);
    if (colorTable[r/2][g/2][b/2] == ORANGE && fabs(pt-&gt;x) &lt; 3.5 && fabs(pt-&gt;y) &lt; 2.25 && fabs(pt-&gt;z) &lt; 0.15 ) {
      inliers.indices.push_back(i);
    }
  }

  pcl::ExtractIndices&lt;pcl::PointXYZRGB&gt; extract;
  extract.setInputCloud(cloudIn);
  extract.setIndices(boost::make_shared&lt;pcl::PointIndices&gt;(inliers));
  extract.setNegative(false);
  extract.filter(*cloudOut);

  if (cloudOut-&gt;points.size() == 0)
    return;

  pcl::EuclideanClusterExtraction&lt;pcl::PointXYZRGB&gt; cluster;
  cluster.setClusterTolerance(0.1);
  cluster.setMinClusterSize(5);
  cluster.setInputCloud(cloudOut);
  std::vector&lt;pcl::PointIndices&gt; clusters;
  cluster.extract(clusters);

  for (unsigned int i = 0; i &lt; clusters.size(); i++) {
    pcl::PointIndices clusterIndex = clusters[i];

    pcl::PointXYZ point(0,0,0);
    for (unsigned int j = 0; j &lt; clusterIndex.indices.size(); j++) {
      point.x += cloudOut-&gt;points[clusterIndex.indices[j]].x;
      point.y += cloudOut-&gt;points[clusterIndex.indices[j]].y;
    }
    point.z = 0;
    point.x /= clusterIndex.indices.size();
    point.y /= clusterIndex.indices.size();
    ballPositions.push_back(point);
  }

  //#NBites
  // Find the local time
  time_t rawtime;
  struct tm *timeinfo;
  time(&rawtime);
  timeinfo = localtime(&rawtime);

  // Declare a filestream
  ofstream myfile;

  // If the ball log file has not yet been named, name it
  if (!strcmp(ballLogFilename, "\0"))
  {
    strcat(ballLogFilename, "ball");
    appendDateToString(ballLogFilename, timeinfo);
    strcat(ballLogFilename, ".log");
  }

  // Open the log file and print a timestamp to it
  myfile.open(ballLogFilename, ios::app);
  myfile &lt;&lt; asctime(timeinfo);

  // Print the position of the balls to the file, or print a message if no
  // balls were detected
  if (ballPositions.size() == 0)
  {
    myfile &lt;&lt; "  No balls detected at this time\n";
  }
  else
  {
    for (uint ii = 0; ii &lt; ballPositions.size(); ii++)
    {
      pcl::PointXYZ point(0,0,0);
      point = translateOrigin(ballPositions[ii]);
      myfile &lt;&lt; "  Ball " &lt;&lt; ii &lt;&lt; ": " &lt;&lt; point.x &lt;&lt; ", " &lt;&lt; point.y &lt;&lt; "\n";
    }
  }

  // Close the file
  myfile.close();
}

/**
 * \brief  Function to detect robots given the transformed point cloud from the kinect
 * \param cloudIn The transformed point cloud from the Kinect
 * \param ballPositions The robot positions
 * \param cloudOut The clusters contributing to the detected robots
 */
void detectRobots(pcl::PointCloud&lt;pcl::PointXYZRGB&gt;::Ptr cloudIn, std::vector&lt;pcl::PointXYZ&gt; &robotPositions, pcl::PointCloud&lt;pcl::PointXYZRGB&gt;::Ptr cloudOut) {

  pcl::PointIndices inliers;

  robotPositions.clear();

  for (unsigned int i = 0; i &lt; cloudIn-&gt;points.size(); i++) {
    pcl::PointXYZRGB *pt = &cloudIn-&gt;points[i];
    if (pt-&gt;z &gt; 0.25 && pt-&gt;y &lt; 2 && pt-&gt;y &gt; -2 && pt-&gt;x &lt; 2.75 && pt-&gt;x &gt; -2.75) {
      inliers.indices.push_back(i);
    }
  }

  pcl::ExtractIndices&lt;pcl::PointXYZRGB&gt; extract;
  extract.setInputCloud(cloudIn);
  extract.setIndices(boost::make_shared&lt;pcl::PointIndices&gt;(inliers));
  extract.setNegative(false);
  extract.filter(*cloudOut);

  if (cloudOut-&gt;points.size() == 0)
    return;

  pcl::EuclideanClusterExtraction&lt;pcl::PointXYZRGB&gt; cluster;
  cluster.setClusterTolerance(0.1);
  cluster.setMinClusterSize(200);
  cluster.setInputCloud(cloudOut);
  std::vector&lt;pcl::PointIndices&gt; clusters;
  cluster.extract(clusters);

  for (unsigned int i = 0; i &lt; clusters.size(); i++) {
    pcl::PointIndices clusterIndex = clusters[i];

    pcl::PointXYZ point(0,0,0);
    bool highPoint = false;
    for (unsigned int j = 0; j &lt; clusterIndex.indices.size(); j++) {
      if (cloudOut-&gt;points[clusterIndex.indices[j]].z &gt; 0.7) {
        highPoint = true;
      }
      point.x += cloudOut-&gt;points[clusterIndex.indices[j]].x;
      point.y += cloudOut-&gt;points[clusterIndex.indices[j]].y;
    }
    if (highPoint)
      continue;
    point.z = 0;
    point.x /= clusterIndex.indices.size();
    point.y /= clusterIndex.indices.size();
    robotPositions.push_back(point);
  }

  //#NBites
  // Find the local time
  time_t rawtime;
  struct tm *timeinfo;
  time(&rawtime);
  timeinfo = localtime(&rawtime);

  // Declare a filestream
  ofstream myfile;

  // If the robot log file has not yet been named, name it
  if (!strcmp(robotLogFilename, "\0"))
  {
    strcat(robotLogFilename, "robot");
    appendDateToString(robotLogFilename, timeinfo);
    strcat(robotLogFilename, ".log");
  }

  // Open the log file and print a timestamp to it
  myfile.open(robotLogFilename, ios::app);
  myfile &lt;&lt; asctime(timeinfo);

  // Print the position of the robots to the file, or print a message if no
  // robots were detected
  if (robotPositions.size() == 0)
  {
    myfile &lt;&lt; "  No robots detected at this time\n";
  }
  else
  {
    for (uint ii = 0; ii &lt; robotPositions.size(); ii++)
    {
      pcl::PointXYZ point(0,0,0);
      point = translateOrigin(robotPositions[ii]);
      myfile &lt;&lt; "  Robot " &lt;&lt; ii &lt;&lt; ": " &lt;&lt; point.x &lt;&lt; ", " &lt;&lt; point.y &lt;&lt; "\n";
    }
  }
 
  // Close the file
  myfile.close();
}

/**
 * \brief   Callback function for the point cloud message received from the kinect driver
 */
void cloudCallback (const sensor_msgs::PointCloud2ConstPtr& cloudPtrFromMsg) {
  mCloud.lock();
  cloudPtr = cloudPtrFromMsg;
  mCloud.unlock();
}

/**
 * \brief   Helper function to get parameters from the command line, or a ROS parameter server
 */
void getParameters(ros::NodeHandle &nh, int argc, char ** argv) {

  qSize = 1;
  cloudTopic = "input";
  calibFile = "data/calib.txt";
  colorTableFile = "data/default.col";
  mode = 1;

  terminal_tools::parse_argument (argc, argv, "-qsize", qSize);
  terminal_tools::parse_argument (argc, argv, "-calibFile", calibFile);
  terminal_tools::parse_argument (argc, argv, "-logFile", logFile);
  terminal_tools::parse_argument (argc, argv, "-colorTableFile", colorTableFile);
  terminal_tools::parse_argument (argc, argv, "-mode", mode);

  ROS_INFO("Calib File: %s", calibFile.c_str());
  ROS_INFO("Log File: %s", logFile.c_str());
  ROS_INFO("ColorTable File: %s", colorTableFile.c_str());
}

int main (int argc, char** argv) {
  ros::init (argc, argv, "pointcloud_online_viewer");
  ros::NodeHandle nh;

  getParameters(nh, argc, argv);

  // Create a ROS subscriber for the point cloud
  ros::Subscriber subCloud = nh.subscribe (cloudTopic, qSize, cloudCallback);

  // Get transformation that needs to be applied to each input cloud to get the cloud in the correct reference frame
  std::ifstream fin(calibFile.c_str());
  if (!fin) {
    ROS_ERROR("Unable to open calibration file!!");
    return -1;
  }
  for (int i = 0; i &lt; 4; i++) {
    for (int j = 0; j &lt; 4; j++) {
      fin &gt;&gt; transformMatrix(i,j);
    }
  }
  fin.close();

  pcl_visualization::PCLVisualizer visualizer(argc, argv, "PointCloud");
  visualizer.addCoordinateSystem(); // Good for reference
  ground_truth::FieldProvider field;
  field.get3dField(visualizer);

  pcl::PointCloud&lt;pcl::PointXYZRGB&gt;::Ptr cloud(new pcl::PointCloud&lt;pcl::PointXYZRGB&gt;);
  pcl::PointCloud&lt;pcl::PointXYZRGB&gt;::Ptr cloudSwap(new pcl::PointCloud&lt;pcl::PointXYZRGB&gt;);
  pcl::PointCloud&lt;pcl::PointXYZRGB&gt;::Ptr cloudDisplay;
  
  loadColorTable();

  std::ofstream log(logFile.c_str());

  while (nh.ok ()) {

    // Spin
    ros::spinOnce ();
    ros::Duration (0.001).sleep ();
    visualizer.spinOnce(10);

    // If no cloud received yet, continue
    if (!cloudPtr)
      continue;

    if (cloudPtr == oldCloudPtr)
      continue;

    // Convert to PointCloud&lt;T&gt;
    mCloud.lock ();

    pcl::fromROSMsg (*cloudPtr, *cloud);

    // Apply transformation to get the correct reference frame
    pcl::transformPointCloud(*cloud, *cloudSwap, transformMatrix);

    // Apply filter to extract only those points which are on the field

    if (mode == FULL) {

      pcl::PointIndices inliers;
      for (unsigned int i = 0; i &lt; cloudSwap-&gt;points.size(); i++) {
        pcl::PointXYZRGB *pt = &cloudSwap-&gt;points[i];
        if (pcl_isfinite(pt-&gt;x)) {
          inliers.indices.push_back(i);
        }
      }
      pcl::ExtractIndices&lt;pcl::PointXYZRGB&gt; extract;
      extract.setInputCloud(cloudSwap);
      extract.setIndices(boost::make_shared&lt;pcl::PointIndices&gt;(inliers));
      extract.setNegative(false);
      extract.filter(*cloud);
      
      cloudDisplay.reset(new pcl::PointCloud&lt;pcl::PointXYZRGB&gt;);
      *cloudDisplay = *cloud;
    } else {

      cloudDisplay.reset(new pcl::PointCloud&lt;pcl::PointXYZRGB&gt;);
      // Ball
      std::vector&lt;pcl::PointXYZ&gt; ballPositions;
      detectBall(cloudSwap, ballPositions, cloud);
      for (unsigned int i = 0; i &lt; numBallsDisplayed; i++) {
        visualizer.removeShape(getUniqueName("ball", i));
      }
      for (unsigned int i = 0; i &lt; ballPositions.size(); i++) {
        visualizer.addSphere(ballPositions[i], 0.05, 1.0, 0.4, 0.0, getUniqueName("ball", i));
      }
      numBallsDisplayed = ballPositions.size();

      /* 
      //Sample log file code
      log &lt;&lt; std::fixed &lt;&lt; getSystemTime() &lt;&lt; ",";
      if (ballPositions.size() == 0) {
        log &lt;&lt; "-7," &lt;&lt; "-7,";
      } else if (ballPositions.size() == 1) {
        log &lt;&lt; ballPositions[0].x &lt;&lt; "," &lt;&lt; ballPositions[0].y &lt;&lt; ",";
      }
      */

      // Robots
      std::vector&lt;pcl::PointXYZ&gt; robotPositions;
      detectRobots(cloudSwap, robotPositions, cloud);
      *cloudDisplay = *cloud;                           // Display the cloud
      for (unsigned int i = 0; i &lt; numRobotsDisplayed; i++) {
        visualizer.removeShape(getUniqueName("robot", i));
      }
      for (unsigned int i = 0; i &lt; robotPositions.size(); i++) {
        visualizer.addSphere(robotPositions[i], 0.1, 1.0, 1.0, 1.0, getUniqueName("robot", i));
      }
      numRobotsDisplayed = robotPositions.size();

      /*
      //Sample log file code
      if (robotPositions.size() == 0) {
        log &lt;&lt; "-7," &lt;&lt; "-7,";
      } else if (robotPositions.size() == 1) {
        log &lt;&lt; robotPositions[0].x &lt;&lt; "," &lt;&lt; robotPositions[0].y &lt;&lt; ",";
      }
      log &lt;&lt; std::endl;
      */

    }

    visualizer.removePointCloud();
    colorHandler.reset (new pcl_visualization::PointCloudColorHandlerRGBField&lt;pcl::PointXYZRGB&gt; (*cloudDisplay));
    geometryHandler.reset (new pcl_visualization::PointCloudGeometryHandlerXYZ&lt;pcl::PointXYZRGB&gt; (*cloudDisplay));
    visualizer.addPointCloud&lt;pcl::PointXYZRGB&gt;(*cloudDisplay, *colorHandler, *geometryHandler);

    oldCloudPtr = cloudPtr;

    mCloud.unlock ();
  }
  log.close();
  return (0);
}
</pre>