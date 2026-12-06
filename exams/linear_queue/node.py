class Node:
    
    def __init__(self, ticket_id, employee_name, issue_description, priority):
        self.ticket_id = ticket_id
        self.employee_name = employee_name
        self.issue_description = issue_description
        self.priority = priority
        
        self.next = None
        
    
    @property
    def patient_id(self):
        return self.__patient_id
    
    @property
    def name(self):
        return self.__name
    
    @property
    def age(self):
        return self.__age
    
    @property
    def next(self):
        return self.__next
    
    @patient_id.setter
    def patient_id(self, patient_id):
        self.__patient_id = patient_id
        
    @name.setter
    def name(self, name):
        self.__name = name
        
    @age.setter
    def age(self, age):
        self.__age = age
        
    @next.setter
    def next(self, next):
        self.__next = next
