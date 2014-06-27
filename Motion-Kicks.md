Creating a motion kick for the bhuman walk engine:

1)` each kick has its own file in nbites/src/man/motion/bhwalk/Config/Kicks

2) Other files that need to add kick:
   i) .../bhwalk/Representations/MotionControl/WalkRequest.h
      starting on line 27 is ENUM. Add to the end of the list the name of your file. A mirrored version of your   /     kick for the opposite foot will be generated automatically so you must a file name for left and right (i.e /     make sure you add two files or it will not compile but only one kick file needs to be made)
  ii) .../bhwalk/BHWalkProvider.cpp
      starting on line 226 is a series of if statements. make an identical one for each of the files you added  /     to WalkRequest incrementing the kickType as is done for all the others and set kickType to                 /     WalkRequest::<name you gave the files in WalkRequest>
  iii) .../behaviors/KickDecider/kicks.py
       motion kicks star at line 69. just follow the format, come up with a name for your kicks (all caps) and   /      make a sweet spot and heading. also in chooseAlignedKickFromKick(player, kick) add the appropriate     /      alignment adjustment for your kick. note, side kicks do not need to do this if appropriately named
   iV) .../behaviors/kcikDecider/KickDecider2.py
       add your kicks to the list in the initializer and in motionKicks() set the appropriate value of the    /      list to your kick as named in kicks
    V) .../behaviors/navigator/NavHelper.py
       follow the format of the elif s starting at line 79. this is how you set your kick name in kicks to the /      BHWalk file you made. Make sure you order the kicks the same as in WalkRequest.h
   iv) .../behaviors/headTracker/TrackingConstants.py
       add your kick following the format and tell the head tracker which way to look after your kick