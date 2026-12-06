from parcel_processing_system import ParcelProcessingSystem


system = ParcelProcessingSystem()


system.add_parcel("parcel-01", 5)
print(system.add_parcel("parcel-02((((", 10))
system.add_parcel("parcel-03", 15)

print(system.add_parcel("parcel-01", 16)) # duplicate tracking ID
print(system.add_parcel("parcel+01", 17)) # tracking ID with invalid characters
print(system.add_parcel("parcel-100", 0)) # weight of 0

print(system.add_parcel("parcel-500((((", 10))


