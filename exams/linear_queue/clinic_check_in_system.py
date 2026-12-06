from linear_queue import Queue


class ClinicCheckInSystem:
    
    def __init__(self):
        self.patient_queue = Queue()
        
        
    def register_patient(self, patient_id, name, age):
        # Reject registration if six patients are already waiting
        if self.patient_queue.size() >= 6:
            return f"Patient queue is full! Registration for Patient '{patient_id}' is cancelled."
        
        # Patient ID must be a positive integer
        if patient_id < 0:
            return f"Patient ID '{patient_id}' is invalid! It must be a positive integer."
        
        # Patient ID must not already belong to a waiting patient
        if not self.patient_queue.is_empty():
            current = self.patient_queue.front()
            while current:
                if current.patient_id == patient_id:
                    return f"Patient ID '{patient_id}' is invalid! The ID is already in use."
                current = current.next
        
        # Name must not be empty and must contain only letters and spaces
        if not name.strip() == "":  
            for char in name:
                if char == " ":
                    continue
                elif not char.isalpha():
                    return f"Patient name '{name}' is invalid! The name must contain only letters and spaces."
        else:
            return f"Patient name '{name}' is invalid! The name must not be empty." 
                
        # Age must be an integer from 1 to 120
        if isinstance(age, int) and not isinstance(age, bool):
            if age < 1 or 120 < age:
                return f"Patient age '{age}' is invalid! The age must be from 1 to 120."
        else:
            return f"Patient age '{age}' is invalid! The age must be an integer."
        
        self.patient_queue.enqueue(patient_id, name, age)
        return f"Patient '{patient_id} - {name}' successfully registered!"
        
        
    def call_next_patient(self):
        if self.is_empty():
            return "No patients are waiting."
        else:
            p = self.patient_queue.dequeue()
            return f"Patient {p.patient_id} - '{p.name}' ({p.age}yo)"
        
    
    def peek_next_patient(self):
        if self.is_empty():
            return "No patients are waiting."
        else:
            p = self.patient_queue.front()
            return f"Patient {p.patient_id} - '{p.name}' ({p.age}yo)"
        
    
    def display_patients(self):
        return self.patient_queue.display()
    
    
    def count_patients(self):
        return self.patient_queue.size()
    
    
    def is_empty(self):
        return self.patient_queue.is_empty()
    
