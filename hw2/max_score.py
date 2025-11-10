import math
import random

time = 0
square = 24
speed = 12
turnTime = random.uniform(1.5,3)


ObstacleType ={
    "ring":1,
    "stake":2,
    "Obstacle":3
}

class Map:
    def __init__(self,x_range = square,y_range = square,obstacles = []):
        self.x_range = x_range
        self.y_range = y_range
        self.obstacles = obstacles
    def setObstacles(self,obstacle):
        self.obstacles.append(obstacle)
    def getObstacleslist(self):
        return self.obstacles
    

class Obstacle:
    def __init__(self,x,y):
        self.x = x
        self.y = y

class Ring(Obstacle):
    def __init__(self,x,y,moveable=True):
        super().__init__(x,y)
        self.type = ObstacleType["ring"]
        self.moveable = moveable

class Stake(Obstacle):
    def __init__(self,x,y,moveable=True):
        super().__init__(x,y)
        self.type = ObstacleType["stake"]
        self.moveable = moveable

class Obstacle(Obstacle):
    def __init__(self,x,y,moveable=False):
        super().__init__(x,y)
        self.type = ObstacleType["Obstacle"]
        self.moveable = moveable



def distance(x1,y1,x2,y2):
    return math.sqrt((x2-x1)**2 + (y2-y1)**2)

def getHeading(start,end):
    if end[0] == start[0]:
        if end[1] > start[1]:
            return math.pi/2
        else:
            return -math.pi/2
    return math.atan2(end[1]-start[1],end[0]-start[0])
    


class Robot:
    def __init__(self,x,y,heading,score = 0,max_score = 0):
        self.x = x
        self.y = y
        self.heading = heading
        self.nowPoint = (x,y)
        self.score = score
        self.max_score = max_score
    def moveToTarget(self,target):
        angle = getHeading(self.nowPoint,target)
        if target.type == ObstacleType["ring"]:
            #车头要指向目标点
            time += turnTime
            self.heading = angle
            self.nowPoint = target.x,target.y
            self.score += 1
        if target.type == ObstacleType["stake"]:
            #车尾部要指向目标点
            time += turnTime
            self.heading = math.pi - angle
    



