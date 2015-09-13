Write a behavior that makes the robot walk close to the ball, then stop.

For help, look at existing behaviors. Useful things to use are 'player.brain.nav.goTo(dest)' and RelRobotLocation.

You can make a set of new states in an existing player (pBrunswick, or pNone) or use [this](https://raw.github.com/wiki/northern-bites/nbites/pWalkToBall.py) file to make a new pWalkToBall player (which may be simpler).

Good luck! [Here] (https://raw.github.com/wiki/northern-bites/nbites/WalkToBallStates.py) is one (very simple) solution. See if you can do better!

Pt. II:

1) Pan the head until a ball is found
    *note: Found does not mean saw a ball for 1 frame. It means the ball was seen for a reliable amount of time. For example 5 frames in a row or 4 out of the last 6 frames.
2) Walk toward the ball until it is 20 cm in front of the robot.
    *note: the robot should actively be following the ball with its head while walking
3) Walk directly left until the ball is no longer seen
    *note: again this does not mean losing the ball for one frame
    **note: side-stepping might be unstable so get ready to catch your robot if it falls
4) Come up with a strategy for finding the ball, you can assume it isn't going to move

This should be structured the way we normally write a behavior so here are some conventions, rules, and tips:
- all of the behaviors code can be found at .../nbites/src/man/behaviors
- there are sub directories within behaviors. The important ones for you are navigator (where walking commands are defined), headtracker (where head motions are defined), player (this is where each 'player' or high-level set of behaviors are defined. This is where you will write your code as well).
- 