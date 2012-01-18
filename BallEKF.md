The vision system produces highly noisy measurements which, taken alone, are too unstable to be used in behaviors. To reduce the noise in the ball measurements, while still accurately tracking the ball's movements, we employ an Extended Kalman Filter.

BallEKF Template
=============

The Northern Bites EKF class is a template of 4 parameters: MeasurementType, UpdateModel, dimension, and measurementSize.

MeasurementType and MeasurementSize
------------------------------------

The BallEKF takes a `RangeBearingMeasurement` for its "correction step." The measurements of the ball consist of a distance and bearing estimate to the ball on screen.

UpdateModel
------------

The BallEKF's "update step" takes a `MotionModel` object. The MotionModel class encapsulates a robot's motion over one frame. The delta member variables (F,L,R) store the calculated forward (x-axis), lateral (y-axis), and rotational change.

Dimension
----------

This variable represents size of the EKF's StateVector. The state of the BallEKF is a 6-dimensional vector incorporating knowledge of the ball's (x,y) position, (x,y) velocity, and (x,y) acceleration.

