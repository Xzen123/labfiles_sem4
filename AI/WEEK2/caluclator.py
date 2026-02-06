print("simple calculator")
print("Enter 1st Number")
num1=float(input())
print("Enter 2nd Number")
num2=float(input())
print("Enter the operation")
operation=input()
if operation=='+':
   print((num1)+(num2))
elif operation=='-':
   print(round((num1)-(num2)),3)
elif operation=='*':
    print((num1)*(num2))
elif operation=='/':
    if (num2)==0:
        print("division by zero is not allowed")  
    else :
        result=round(int(num1)/int(num2),3)
        print(result)    
        
else:
        print("invalid operation")