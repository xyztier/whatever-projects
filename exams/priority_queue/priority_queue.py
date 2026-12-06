from node import Node


class PriorityQueue:
    
    def __init__(self):
        self.__front = self.__rear = None
        
        
    def enqueue(self, priority, request_id, building, issue_type):
        new_node = Node(priority, request_id, building, issue_type)
        
        if not self.__front:
            self.__front = new_node
            
        elif priority < self.__front.priority:
            new_node.next = self.__front
            self.__front = new_node
            
        else:
            current = self.__front
            previous = None
            
            while current and current.priority <= priority:
                previous = current
                current = current.next
                
            previous.next = new_node
            new_node.next = current
            
            
    def dequeue(self):
        if not self.__front:
            return None
        
        removed = self.__front
        self.__front = self.__front.next
        if self.__front == self.__rear:
            self.__rear = None
            
        return removed
        
        
    def front(self):
        return self.__front
        
        
    def rear(self):
        return self.__rear
        
        
    def size(self):
        if not self.__front:
            return 0
        
        current = self.__front
        count = 0
        
        while current:
            count += 1
            current = current.next
            
        return count


    def is_empty(self):
        return self.__front == None
