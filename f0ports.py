from array import array

ar = array('Q',[])
ar2 = array('Q',[])

for x in range(0,16):
    ar.append(1<<x)
    pin_adr = x
    #ar2.append(3<<(2*pin_adr))
    shift = pin_adr<<1
    ar2.append(3<<shift)
    #relays_ports[i]->MODER &= ~(uint32_t)(3<<((relays_pins[i]-1)<<2));

#print(ar)


for i in range(0, len(ar2)):
    print (hex(ar[i]) + " " + hex(ar2[i]))

#print(hex(ar2))
