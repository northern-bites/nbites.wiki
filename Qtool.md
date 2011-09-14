### Pre-requirements

The new tool just requires you have the qt sdk installed along side all the other requirements that man necessitates (except for NaoQi - the Aldebaran SDK) and that it can find qmake in your path.

### Code Layout

Each module has its own namespace, folder and cmake build file. The QTool is built around different modules representing different tabs on the GUI and a central DataManager that can feed data to all the modules. 

### Getting it to run

By running
`make run`
while in the qtool folder itself in a bash shell should compile and then run the QTool.