from stack import Stack


class ParcelProcessingSystem:
    
    def __init__(self):
        self.parcel_stack = Stack()
        
        
    def add_parcel(self, tracking_id, weight):
        if not self.is_empty():
            # tracking_id must contain only letters, numbers, or hyphens
            for char in tracking_id:
                if char.isalnum() or char == "-":
                    continue
                else:
                    return f"Parcel '{tracking_id}' must only contain letters, numbers, or hyphens."
                
            # tracking_id must not already be in the stack
            current = self.parcel_stack.top()
            while current:
                if current.tracking_id == tracking_id:
                    return f"Parcel '{tracking_id}' is already in the stack."
                current = current.next
            
            
            # weight must be a number greater than 0 and no more than 30 kilograms
            if weight <= 0:
                return f"The weight '{weight}' of parcel '{tracking_id}' is invalid; it must be a number greater than 0."
            elif weight > 30:
                return f"The weight '{weight}' of parcel '{tracking_id}' is invalid; it must be no more than 30 kilograms."
            #else:
                #return f"Parcel {tracking_id}'s weight is invalid; it must be a number."
        
        self.parcel_stack.push(tracking_id, weight)
        
        
    def process_parcel(self):
        if self.is_empty():
            return "There are no parcels to process."
        
        return self.parcel_stack.pop()
        
        
    def peek_parcel(self):
        if self.is_empty():
            return "No parcels are waiting."
        
        return self.parcel_stack.peek()
        
        
    def display_parcels(self):
        return self.parcel_stack.display()
        

    def is_empty(self):
        return self.parcel_stack.is_empty()
