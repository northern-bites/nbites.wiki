### Pre-requirements

If you set up your code using [[Linux Setup]] then you're good to go. 

### Code Layout

Everything in the QTool is under the namespace `qtool`.
Each module has its own namespace, folder and [a cmake build file](https://github.com/northern-bites/nbites/blob/master/src/qtool/colorcreator/CMakeLists.txt) .
The main application class is called [QTool](https://github.com/northern-bites/nbites/blob/master/src/qtool/QTool.h). This class manages the toolbar and loads all of the other modules. If a module is represented by a widget, it is added as a tab in the application.

### Modules

Each module is usually built around a main widget class that takes care of all the GUI or delegates it to some other helper widgets and some other helper classes. 

If you want dockable widget functionality then you can have your main module widget inherit from QMainWindow (check out [MemoryViewer](https://github.com/northern-bites/nbites/blob/master/src/qtool/viewer/MemoryViewer.h) for a good example of that)

### Getting it to run

By running
`make run`
from the command line while in the qtool folder should compile and then run the QTool.
Other useful commands include
`make debug` (makes a debug version of the qtool)
`make run_gdb` (loads the qtool in gdb)
`make eclipse` (generates an eclipse project file for qtool and man and everything else under cmake)

### The Data Manager

Right now the DataManager is a glorified interface to a man::memory::Memory object. That Memory object is populated with online or offline data from a data source selected in the DataLoader tab. 

### Window sizing

The QTool saves whatever window configuration you have (screen position, width and height) on close to the file src/qtool/.geometry and restores that information on its next open. If your screen resolution is smaller than the QTool's size and you can't reach the window corner to resize it, you can manually change window settings in this file (they are in the order corner X position, corner Y position, window width, window height).

### Log Viewing

Once a log is viewed, the images in it can be browsed by clicking on the </> buttons on the top toolbar (which advance or reverse one frame) or the <<</>>> buttons (which fast forward and rewind ten frames at a time).
The following keys are bound to these functions:
## Binding Set 1  
* A: Rewind
* S: Previous
* D: Next
* F: Fast Forward
## Binding Set 2
* L: Rewind
* K: Previous
* J: Next
* H: Fast Forward
## Binding Set 3
* N: Next
* P: Previous