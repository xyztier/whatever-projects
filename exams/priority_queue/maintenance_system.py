from priority_queue import PriorityQueue


class MaintenanceSystem:
    
    def __init__(self):
        self.maintenance_queue = PriorityQueue()
        
    
    def submit_request(self, priority, request_id, building, issue_type):
        # Reject if the queue is already full
        if self.is_full():
            return "Request queue is already full! Cannot submit any more requests."
        
        # Priority must be an integer from 1 to 3
        if isinstance(priority, int) and not isinstance(priority, bool):
            if priority < 1 or 3 < priority: #if not (1 <= priority <= 3):
                return f"Priority '{priority}' is invalid! It must range from 1 to 3."
        else:
            return f"Priority '{priority}' is invalid! It must be an integer."
            
        # Request ID must start and end with a letter, and contain only letters and digits
        if not request_id.split() == "":
            if request_id[0].isalpha() and request_id[-1].isalpha():
                for char in request_id:
                    if not char.isalnum():
                        return f"Request ID '{request_id}' is invalid! It must contain only letters and digits."
            else:
                return f"Request ID '{request_id}' is invalid! It must start and end with a letter."
        else:
            return f"Request ID '{request_id}' is invalid! Why is it empty?"

        # Request ID must not already be in use
        if not self.is_empty():
            current = self.maintenance_queue.front()
            while current:
                if current.request_id == request_id:
                    return f"Request ID '{request_id}' is invalid! It is already in use."
                current = current.next

        # Building must be "Library", "Laboratory", "Cafeteria", or "Classroom"
        if building.upper() not in ["LIBRARY", "LABORATORY", "CAFETERIA", "CLASSROOM"]:
            return f"Building '{building}' is invalid! It must be 'Library', 'Laboratory', 'Cafeteria', or 'Classroom'."
        
        # Issue type must be "Electrical", "Plumbing", "Furniture", or "Air Conditioning"
        if issue_type.upper() not in ["ELECTRICAL", "PLUMBING", "FURNITURE", "AIR CONDITIONING"]:
            return f"Issue type '{issue_type}' is invalid! It must be 'Electrical', 'Plumbing', 'Furniture', or 'Air Conditioning'."
        
        self.maintenance_queue.enqueue(priority, request_id, building.upper(), issue_type.upper())
        return f"Request ID '{request_id}' successfully submitted!"
        

    def handle_next_request(self):
        if self.is_empty():
            return "No requests are waiting."
        else:
            req = self.maintenance_queue.dequeue()
            return f"({req.priority}) Request '{req.request_id}' - {req.building}, {req.issue_type}"
        
    
    def peek_next_request(self):
        if self.is_empty():
            return "No requests are waiting."
        else:
            req = self.maintenance_queue.front()
            return f"({req.priority}) Request '{req.request_id}' - {req.building}, {req.issue_type}"


    def display_requests(self):
        if self.is_empty():
            return "No requests are waiting."
        
        current = self.maintenance_queue.front()
        output = ""
        
        while current:    
            output += f"({current.priority}) Request '{current.request_id}' - {current.building}, {current.issue_type}"
            
            if current == self.maintenance_queue.front():
                output += " [front]"
                
            current = current.next
                
            if current == self.maintenance_queue.rear():
                output += " [rear]"
            else:
                output += "\n"
        
        return output.strip()


    def count_requests(self):
        return self.maintenance_queue.size()


    def is_empty(self):
        return self.maintenance_queue.is_empty()
    
        
    def is_full(self):
        return self.maintenance_queue.size() >= 6
        
