from node import Node


class Queue:
    
    def __init__(self):
        self.__front = self.__rear = None
        
    
    def enqueue(self, patient_id, name, age):
        new_node = Node(patient_id, name, age)
        
        if self.__front:
            self.__rear.next = new_node
            self.__rear = new_node
        else:
            self.__front = self.__rear = new_node
            
        
    def dequeue(self):
        if not self.__front:
            return None
        
        removed = self.__front
        self.__front = self.__front.next
        
        if self.__front == self.__rear:
            self.__rear = None
        
        return removed
    
    
    def display(self):
        if not self.__front:
            return "Queue is empty"
        
        current = self.__front
        output = ""
        
        while current:
            if current == self.__front:
                output += "(front) "
            
            output += f"[{current.patient_id}, '{current.name}', {current.age}yo] "

            if current == self.__rear:
                output += "(rear)"
                
            current = current.next
                
        return output.strip()
    
    
    def front(self):
        return self.__front
    
    
    def is_empty(self):
        return self.__front == None
    
    
    def size(self):
        if not self.__front:
            return 0
        
        current = self.__front
        count = 0
        
        while current:
            count += 1
            current = current.next
            
        return count
