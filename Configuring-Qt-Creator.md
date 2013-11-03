Qt Creator is an annoyingly competent C++ editor which is capable of most IDE functions. The code navigation tools, syntax highlighting, static code checking, refactoring, and git integration are especially nice. For more information see the [Qt website](http://qt-project.org/wiki/Category:Tools::QtCreator)

Setting it up with our codebase is relatively simple.
1. Download qt creator with `sudo apt-get install qtcreator`
2. Open Qt Creator and go to File->New File or Project
  2.1 Select Other Project under projects, and Emport Existing Project in the right column.
  2.2 In the next section, name your project something, and select your nbites/src directory
  2.3 In the next section, make sure the man, overseer, serenity, share, and tool subdirectorys are checked.

Enjoy! For vim users (Josh), there is a vim mode built in...