from maintenance_system import MaintenanceSystem

m = MaintenanceSystem()
                                                                       #submit                          
print(m.submit_request(1, '', 'Librarycc', 'Electrical'))
print(m.submit_request(1, 'B222B', 'Cafeteria', 'Furniture'))
print(m.submit_request(2, 'C333C', 'Classroom', 'Plumbing'))

print('\nInvalid Request:')                                              #invalid req          
print(m.submit_request(2, 'Tris10', 'Classroom', 'Plumbing'))

print('\nDuplicate Request:')                                              #duplicate req
print(m.submit_request(2, 'A111A', 'Classroom', 'Plumbing'))

print('\nUnsupported Building:')                                             #wrong building
print(m.submit_request(2, 'A000A', 'Balay Namo', 'Plumbing'))

print('\nUnsupported Issue Type:')                                             #wrong issue
print(m.submit_request(2, 'A000A', 'Classroom', 'Hinay signal'))

print('\nInvalid Priority:')                                                  #wrong prio
print(m.submit_request(50, 'A000A', 'Classroom', 'Plumbing'))

print('\nQueue limit:')                                                     #queue limit
print(m.submit_request(2, 'D444D', 'Classroom', 'Plumbing'))
print(m.submit_request(3, 'F666D', 'Classroom', 'Plumbing'))
print(m.submit_request(2, 'E555D', 'Classroom', 'Plumbing'))
print(m.submit_request(3, 'G777D', 'Classroom', 'Plumbing'))

print('\nDisplay:')                                                        #display
print(m.display_requests())

print('\nPeek:')                                                        #peek
print(m.peek_next_request())

print('\nHandle Request:')                                            #handle req
print(m.handle_next_request())

print('\nDisplay:')                                                 #display
print(m.display_requests())

print('\nIs Full:')
print(m.is_full())
