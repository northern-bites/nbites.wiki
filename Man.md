Man cannot obtain lock? Try this!

```
cd ~
man stop
rm nbites/nbites.lock
man restart
```


This happened because man exited without unlocking this file, which needs to be unlocked in order to start man again.