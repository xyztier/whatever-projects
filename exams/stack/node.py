class Node:

    def __init__(self, tracking_id, weight):
        self.tracking_id = tracking_id
        self.weight = weight
        self.next = None
        
        
    @property
    def tracking_id(self):
        return self.__tracking_id
    
    @property
    def weight(self):
        return self.__weight
    
    @property
    def next(self):
        return self.__next
    
    @tracking_id.setter
    def tracking_id(self, tracking_id):
        self.__tracking_id = tracking_id
        
    @weight.setter
    def weight(self, weight):
        self.__weight = weight
        
    @next.setter
    def next(self, next):
        self.__next = next
