# tool8

### overview

Final version of the java based 'nbtool' system developed by [pkoch](https://github.com/philipkoch)

Uses json headers, improves reliability when connecting to and controlling the robots, improves java - c++ interface.

Enforces log structure and eases log parsing.

### change list

- SExpr in log header replaced with json object.  See [json](http://www.json.org/).  Both c++ and java json libs are internal.

- Log data field and full log header no longer visible.  Instead, each log is divided into

- - global log header as json object

- - array of blocks, each with data and individual json object.

### detailed structure