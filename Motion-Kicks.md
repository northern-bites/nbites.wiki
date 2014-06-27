### Creating a motion kick for the bhuman walk engine:

1) each kick has its own file in nbites/src/man/motion/bhwalk/Config/Kicks
   * Below is an example of what one of these files looks like
   * The first block of code has not been analyzed yet and is untouched from file to file so just keep this unless you figure out how to control each. The preStepSize and StepSize have to do with the size and speed of the steps before and during the kick (according to unclear bhuman documentation)
   * it is unclear what proceed means. We have ideas that it is related to timing however they have been greatly altered and the effects are unclear as a result I have not yet changed them from the original bhuman kicks
   * There are many ways to design kicks from scratch but I highly recomend following the format of the one below, keeping all of proceeds and setLegs, only altering the setLegs to what you want to happen at each call
   * setLeg has 6 parameters
      * the first three are x, y, and z translation directions
      * the exact value of these is unclear but I am thinking it might be a percentage to max translation at 100 and max backwards translation at -100, but this theory may be incorrect, however it seems excessive to ever go greater than 100 anyways.
      * the last three are rotational values. these have not been played with yet (all left at 0)
      * The setLegs are ordered and executed in order almost like a sweet move would be. But it seems like the values do not refer to a global leg position but rather a relative position to where the foot would normally be during the step, but this is not confirmed

* setType walking
* setPreStepSize 30 -20 0 0 0 0
* setStepSize 30 0 0 0 0 0
* setRefX 4
* setDuration 800
* 
* proceed 800
* setLeg -10 0 5 0 0 0
* proceed 100
* setLeg -15 0 10 0 0 0
* proceed 1
* setLeg 100 0 15 0 0 0
* proceed 200
* setLeg 40 0 15 0 0 0
* proceed 800
* 
* 
2) Other files that need to add kick:
   * .../bhwalk/Representations/MotionControl/WalkRequest.h
       * starting on line 27 is ENUM. Add to the end of the list the name of your file. A mirrored version of your kick for the opposite foot will be generated automatically so you must a file name for left and right (i.e make sure you add two files or it will not compile but only one kick file needs to be made)                                                     
   * .../bhwalk/BHWalkProvider.cpp
       * starting on line 226 is a series of if statements. make an identical one for each of the files you added to WalkRequest incrementing the kickType as is done for all the others and set kickType to                WalkRequest::[name you gave the files in WalkRequest]
   * .../behaviors/KickDecider/kicks.py
       * motion kicks star at line 69. just follow the format, come up with a name for your kicks (all caps) and make a sweet spot and heading. also in chooseAlignedKickFromKick(player, kick) add the appropriate alignment adjustment for your kick. note, side kicks do not need to do this if appropriately named
   * .../behaviors/kcikDecider/KickDecider2.py
       * add your kicks to the list in the initializer and in motionKicks() set the appropriate value of the list to your kick as named in kicks
   * .../behaviors/navigator/NavHelper.py
       * follow the format of the elif s starting at line 79. this is how you set your kick name in kicks to the BHWalk file you made. Make sure you order the kicks the same as in WalkRequest.h
   * .../behaviors/headTracker/TrackingConstants.py
       * add your kick following the format and tell the head tracker which way to look after your kick