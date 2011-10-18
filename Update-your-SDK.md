###If you ran the script to set up your computer:
Download the latest SDK from the server, link [here](https://robocup.bowdoin.edu/files/software/nao/NaoQi/1.10.52/naoqi-sdk-1.10.52-linux-nbites.tar.gz).

Extract this file and move it to nbites/lib. In other words, run, in the directory where you downloaded the file

`$> tar -xvzf [filename].tar.gz`

Then move the file using

`$> sudo mv [extracted file] [path-to-nbites]/nbites/lib/nao-1.10.52`  
if your version is 1.10.52.

Then edit your nbites.bash (in /util/scripts) so that the line  

` export AL_DIR=[some_path]/nbites/lib/naoqi-sdk-1.10.52-linux`  

contains the right version number (1.10.XX is the version number).

###If you have the old-school setup:
Download the latest SDK from the server, link [here](https://robocup.bowdoin.edu/files/software/nao/NaoQi/1.10.52/naoqi-sdk-1.10.52-linux-nbites.tar.gz/).

Extract this file and move it to a suitable place, usually /usr/local/nao-[version]. This location may change based on personal preference. In other words, run, in the directory where you downloaded the file

`$> tar -xvzf [filename].tar.gz`

Then move the file using

`$> sudo mv [extracted file] /usr/local/nao-1.10.44`  
if your version is 1.10.44.

Finally, create a symlink for the directory. This connects it to the AL_DIR variable you set in .bashrc. If you already had a symlink, remove it.

`$> sudo rm -rf /usr/local/nao`  
`$> sudo ln -s /usr/local/nao-1.10.44/ /usr/local/nao`  