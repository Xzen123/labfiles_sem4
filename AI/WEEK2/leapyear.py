print("leap year calculator")
print("enter the year")
year=input()
if int(year)%4==0:
    if int(year)%100==0:
        if int(year)%400==0:
            print(f"{year} is a leap year")
        else:
            print(f"{year} is not a leap year")
    else:
        print(f"{year} is a leap year")
else:
    print(f"{year} is not a leap year")
    