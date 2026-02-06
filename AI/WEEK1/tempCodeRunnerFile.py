import random as rd
#task A
#schema using tuple
schema =("hours_studied","attendance","department","marks")
#tuple is used because it's immutable and ensures data integrity 
#and schema is rarely changed once defined.

#task B
#store raw records using list
#generate random data for 60 students
departments = ["CSE", "ECE", "CIVIL", "MECH","EE","ARCH"]
HOURS_STUDIED_RANGE = (0, 10)
ATTENDANCE_RANGE = (50, 100)
records = []
for _ in range(60): 
    hours_studied = rd.randint(*HOURS_STUDIED_RANGE)
    attendance = rd.randint(*ATTENDANCE_RANGE)
    department = rd.choice(departments)
    marks = rd.randint(0, 100)  
    records.append((hours_studied, attendance, department, marks))
#change random 10 students either hours_studied or attendance to none to simulate missing data
for _ in range(10):
    index = rd.randint(0, 59)
    field_to_null = rd.choice([0, 1]) 
    record = list(records[index])
    record[field_to_null] = None
    records[index] = tuple(record)
print("Raw records:")
for record in records:
    print(record)

#TASK C 
VALID_DEPTS = {"CSE", "ECE", "CIVIL", "MECH"}
#code to detect invalid departments 
invalid_records = ()

for record in records:
    if record[2] not in VALID_DEPTS:
        invalid_records.append(record)
        print(invalid_records.department)


    
