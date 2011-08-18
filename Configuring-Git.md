[Git](http://git-scm.com/about) is an extremely useful tool for keeping track of changes to code over time, especially when you have many people working on one code base. In order to get the Northern Bites' code, you first need to get git. See [this page](http://help.github.com/linux-set-up-git/) for info about setting up. NBites-specific instructions follow.

## 1. Make sure git is installed. ##

See [[Linux Setup]]. 

## 2. Create a GitHub account. 

Go to [GitHub](http://www.github.com/) and create an account (it's free!). If you're here, you probably already did this, seeing as this wiki is part of GitHub. Your username should be the same as your Bowdoin username, for simplicity's sake. 

## 3. Add your ssh-key. ##
There are very clear instructions [here](http://help.github.com/linux-set-up-git/); see Set Up SSH Keys. If this doesn't work, you should also add the private key, which they don't tell you in the guide.

## 4. Fork the code. ##
Our main repository is called nbites. You should create your own fork of this repository.
Go to the [project link](https://github.com/northern-bites/nbites) and click 'Fork.' You'll wind up with a project in your repositories list that is connected to the main repository under the northern-bites account. You may also want to 'follow' the northern-bites account and the accounts of other members of the team.

## 5. Download the code. ##
Run, with your_username being your GitHub username:

`$> git clone git@github.com:your_username/nbites.git`

## 6. Initialize submodules. ##
To use the 'remote' application in our source, you also need to initialize the git submodules. To do this, run the following commands:

`$> cd nbites/ #cd to the root of the nbites repository`  
`$> git submodule init`  
`$> git submodule update`  

This will download the other sources needed for compilation.

## 7. Set your user options. ##
Set your name:

`$> git config --global user.name "Robot C. Ball"`

Set your email:

`$> git config --global user.email "rball@bowdoin.edu"`

Git will attach your information to your commits, so be sure your set this info, or you will confuse people as to who it doing what work.

If you are working on someone else's user name, or on a shared account, you will not want to set these globally. If you leave off the '--global' option, you can sent these values for each individual git repository, thus enabling multiple people to maintain separate repositories on the same computer. Keep in mind that we would like to maintain accountability for all code changes, less for blaming people when something goes wrong than for being able to find out who to talk to about a problem.



