#tim uptade frequency = TIM_CLK/(TIM_PSC+1)/(TIM_ARR + 1)

TIM_CLK = 24e6
TIM_PSC = 3200
TIM_ARR = 0xffff

#0xffff = 16 535

TIM_TICK = 1/(TIM_CLK/(TIM_PSC + 1))
TIM_ARR = 1/TIM_TICK


print(TIM_ARR)
