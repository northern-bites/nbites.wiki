Download the latest SDK from the server, link [here](https://robocup.bowdoin.edu/files/software/nao/NaoQi/1.10.52/naoqi-sdk-1.12.3-linux-nbites.tar.gz).

Extract this file and move it to nbites/lib. In other words, run, in the directory where you downloaded the file

`$> tar -xvzf [filename].tar.gz`

Then move the file using

`$> mv [extracted file] [path-to-nbites]/nbites/lib/`  

Then edit your nbites.bash (in /util/scripts) so that the line  

` export AL_DIR=[some_path]/nbites/lib/naoqi-sdk-X.XX.XX-linux`  

contains the right version number (X.XX.XX is the version number).
