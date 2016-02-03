Our obstacle detection module is composed of three components:
* Vision --> to be replaced with Megan's Robot Detection Module
* [Sonars](https://github.com/northern-bites/nbites/tree/master/src/man/sensors)
* [Arms](https://github.com/northern-bites/nbites/tree/master/src/man/arms)

## Directions
9 directions. First one is none (i.e. no obstacle). 8 Directions: starting at North in front of the robot, going in clockwise direction.

## ArmContactModule
* detects which direction the arms are being pushed in
* if both arms pushed backwards, obstacle in front
* if both arms pushed forward, obstacle behind and etc.
* calculates direction based on arm displacement
* only accounts for one obstacle, if arms pushed into opposite discretions we do nothing because we are unable to detect    where the obstacle is
* used when running directly into robots, otherwise not very useful.

## ObstacleModule

**method: run()**
* runs every frame
* obstacleDistance[] -> tells us distance of obstacles from where we are in each of 8 directions
* obstacleDetectors[] -> tells us what module detected the obstacle (sonars, arms, vision) in each of 8 directions
* variables **usingArms**, **usingSonars**, **usingVision** let us turn off methods of detection for particular robots, e.g. V5s have unreliable sonars
* JSON file that sets usingArms, usingSonars, usingVision can be found in ObstacleModule.h

* if usingArms, processArms method is run; returns which direction the obstacle is in (enums in Obstacle.proto). returns position, distance and which detector
*Obstacle.proto message used for obstacle detection in general
*if usingSonars do the same thing for sonars

Information from Sonars and Arms is combined into one entity, information from vision represents a separate entity.
* if anything is turned off, we will use whatever information we have available

**method: processSonars()**
