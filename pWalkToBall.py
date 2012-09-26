from . import SoccerFSA
from . import WalkToBallStates

class SoccerPlayer(SoccerFSA.SoccerFSA):
    def __init__(self, brain):
        SoccerFSA.SoccerFSA.__init__(self,brain)
        self.addStates(WalkToBallStates)
        self.setName('pWalkToBall')
