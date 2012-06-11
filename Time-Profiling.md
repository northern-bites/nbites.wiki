## For Online C++ Code ##  
When you run `make atom`, set the USE_TIME_PROFILING option to ON. Once our code has run for the number of frames specified in [Man.cpp](https://github.com/northern-bites/nbites/blob/master/src/man/Man.cpp#L46), it will automatically print all of the data it gathered into the nblog. If you ran `nao restart && naolog`, you will see it automatically. Easy!

## For Python ##
Make sure /usr/lib/python2.6/ contains cProfile.py and pstats.py (Nao NextGen comes with these). Uncomment these imports in [Brain.py](https://github.com/northern-bites/nbites/blob/master/src/man/noggin/Brain.py#L7). Replace [this line in Noggin.cpp](https://github.com/northern-bites/nbites/blob/master/src/man/noggin/Noggin.cpp#L280) so that it says "profile" instead of "run."
You may also want to change the name of the output file in Brain.profile to a full path so that it is easy to find on the robot.

Now start up the robot and let it run for a given time. Brain.profile has a counter if you want a specific number of frames. This will produce the specified output file, which you can now copy to your own computer.

A good viewer for this file is [RunSnakeRun](http://www.vrplumber.com/programming/runsnakerun/). Run the commands in the Installation section of the RunSnake webpage. Then, to see the profiler output, you can run:
  
`runsnake <path-to-output-file>`  

This will visualize the profiling data!

##For QTool##
Under construction.