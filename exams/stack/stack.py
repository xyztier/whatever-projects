from node import Node


class Stack:
    
    def __init__(self):
        self.__top = None
        
        
    def push(self, tracking_id, weight):
        new_node = Node(tracking_id, weight)
        
        if self.__top:
            new_node.next = self.__top
            
        self.__top = new_node
        
        
    def pop(self):
        if not self.__top:
            return None
        
        tracking_id = self.__top.tracking_id
        weight = self.__top.weight
        
        self.__top = self.__top.next
        
        return tracking_id, weight
        
        
    def peek(self):
        return self.__top.tracking_id, self.__top.weight
    
    
    def display(self):
        if self.is_empty():
            return "Stack is empty."
        
        current = self.__top
        output = ""
        
        while current:
            output += f"('{current.tracking_id}', {current.weight}) "
            current = current.next
        
        return output.strip()
    
    
    def is_empty(self):
        return self.__top == None
    
    
    def top(self):
        return self.__top
