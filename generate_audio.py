#!/usr/bin/env python3

import math
from math import sin
from typing import Callable

def map(v: float, i_min: float, i_max: float, o_min: float, o_max: float) -> float:
    return ((v - i_min)/(i_max-i_min)) * (o_max-o_min) + o_min

def to_sample_range(sample: float) -> int:
    # print(f"{sample=}")
    return int(round(map(sample,-1.0, 1.0,-2**15, 2**15-1)))

def generate_data(fn: Callable[[float], float], sample_rate: int, duration_ms: int):
    return (to_sample_range(fn(x/sample_rate)) for x in range(sample_rate//1000 * duration_ms))
    

# data = [int(math.floor(map(sin(x/64*math.pi),-1.0,1.0,-2**15,2**15-1))) for x in range(2**18+1)]
def sin_freq(x: float, freq: float, amp: float) -> float:
    return sin(x*math.pi * freq)*amp

freq = 330.0
amp = 0.5
sample_rate = 48000
dur = 500

data1 = list(generate_data(lambda x: sin_freq(x, freq, amp) + sin_freq(x, freq*1.5, amp*0.75), sample_rate, dur))
freq = 440.0
data2 = list(generate_data(lambda x: sin_freq(x, freq, amp) + sin_freq(x, freq*1.5, amp*0.75), sample_rate, dur))
data = data1 + data2 
# print(f"First num data[0]={next(data)}")

# Raw audio file
with open("/tmp/audio.raw", "wb") as f:
    for num in data:
        # print(f"{num=}")
        f.write(int.to_bytes(num, length=2, signed=True, byteorder='little'))

data = generate_data(lambda x: sin_freq(x, freq, amp), sample_rate, dur)
# txt file for copying into header
with open("/tmp/audio.txt", "w") as f:
    for num in data:
        f.write(f"((short){num}),\n")
