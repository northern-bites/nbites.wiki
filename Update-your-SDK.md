Download the latest SDK and toolchain from the server, link [here](https://robocup.bowdoin.edu/files/software/nao/NaoQi/). You will want both naoqi-sdk-...-.tar.gz and nbites-atom-toolchain-...-tar.gz.

Extract the SDK file and move it to nbites/lib. In other words, run, in the directory where you downloaded the file

`$> tar -xvzf [filename].tar.gz`

Then move the file using

`$> mv [extracted file] [path-to-nbites]/nbites/lib/`  

Then edit your nbites.bash (in /util/scripts) so that the line  

` export AL_DIR=[some_path]/nbites/lib/naoqi-sdk-X.XX.XX-linux`  

contains the right version number (X.XX.XX is the version number).

Extract the toolchain file and move it to nbites/lib/atomtoolchain. It *must* be named nbites/lib/atomtoolchain for the build system to find it.