from clinic_check_in_system import ClinicCheckInSystem


system = ClinicCheckInSystem()
    

print(system.register_patient(1, "Alex", 100))
print(system.register_patient(2, "Baoboyo", 10))
print(system.register_patient(3, "Chinchong", 15))
print(system.register_patient(4, "Doriqueez", 20))
print(system.register_patient(5, "Espadero", 50))
print(system.register_patient(6, "Fritz", 50))
print(system.register_patient(7, "Garfield", 50))

print(f"Called: {system.call_next_patient()}")
  
print(system.display_patients())

