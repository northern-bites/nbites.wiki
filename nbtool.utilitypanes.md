Utility panes are intended to allow for arbitrary types of displays to be created and, if the user requests, displayed, in the context of the main tool – i.e. in the same process.
* For instance, one utility pane allows the user to explore the YUV color space.  It might supply other parts of the tool with a specific color selected by the user. ([YUVColors](https://github.com/northern-bites/nbites/blob/master/src/nbtool/src/nbtool/gui/utilitypanes/YUVColors.java))

* Another utility pane shows the state of all threads active in the tool ([ThreadStateUtility](https://github.com/northern-bites/nbites/blob/master/src/nbtool/src/nbtool/gui/utilitypanes/ThreadStateUtility.java))

* Another utility manages which logviews are loaded when the user clicks on a log, and their order ( [LogToViewUtility](https://github.com/northern-bites/nbites/blob/master/src/nbtool/src/nbtool/gui/utilitypanes/LogToViewUtility.java) )
