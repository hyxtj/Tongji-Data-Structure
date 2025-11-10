def myprint(n):
    if n > 0:
        print(n)
        myprint(n-2)
    else:
        print(n)
        if n > -1:
            myprint(n+1)

myprint(2)
