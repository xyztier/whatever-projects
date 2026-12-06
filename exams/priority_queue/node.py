class Node:
    
    def __init__(self, priority, request_id, building, issue_type):
        self.priority = priority
        self.request_id = request_id
        self.building = building
        self.issue_type = issue_type
        self.next = None
        
    
    @property
    def priority(self):
        return self.__priority
    
    @property
    def request_id(self):
        return self.__request_id
    
    @property
    def building(self):
        return self.__building
    
    @property
    def issue_type(self):
        return self.__issue_type
    
    @property
    def next(self):
        return self.__next
    
    @priority.setter
    def priority(self, priority):
        self.__priority = priority
        
    @request_id.setter
    def request_id(self, request_id):
        self.__request_id = request_id
        
    @building.setter
    def building(self, building):
        self.__building = building
        
    @issue_type.setter
    def issue_type(self, issue_type):
        self.__issue_type = issue_type
        
    @next.setter
    def next(self, next):
        self.__next = next
        
        

