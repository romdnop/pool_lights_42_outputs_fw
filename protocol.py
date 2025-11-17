RData = 100


for i in range(0,100):
    relay = ((RData - 100)>>1)+1
    state = ((RData - 100) - ((relay - 1)<<1))
    print("Data: %d Relay: %d State: %d" % (RData,relay, state))
    RData += 1


