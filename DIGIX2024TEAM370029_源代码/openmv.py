import sensor, image, time
from pyb import Pin
import struct
from pyb import UART
import json
from pyb import LED
import math

sensor.reset() # Initialize the camera sensor.
sensor.set_pixformat(sensor.RGB565) # use RGB565.
sensor.set_framesize(sensor.QQVGA) # use QQVGA for speed.
sensor.skip_frames(10) # Let new settings take affect.
sensor.set_auto_whitebal(False) # turn this off.
sensor.set_vflip(True)
sensor.set_hmirror(True)
clock = time.clock() # Tracks FPS.
p=0
q=0
i=0
j=0
ppp=0
queding=4
uart =UART(3, 9600)  #串口3，波特率115200
uart.init(9600, bits=8, parity=None, stop=1)  #8位数据位，无校验位，1位停止

red_thresholdqian   = (1, 40, 22, 127, 0, 45)
red_threshold1=(24, 37, 15, 56, -6, 36)
blue_threshold2   = (5, 26, -10, 20, -38, -13)
green_threshold2   = (11, 35, -40, -18, -6, 28)
blue_threshold1=(33, 54, -34, -3, -43, -7)
green_thresholdqian=(0, 64, -128, -42, 24, 69)
green_threshold1=(36, 55, -43, -19, 16, 39)
size_threshold = 2000
LED(1).off()
LED(2).off()
LED(4).off()

def find_max(blobs):
    max_size=0
    for blob in blobs:
        if blob[2]*blob[3] > max_size:
            max_blob=blob
            max_size = blob[2]*blob[3]
    return max_blob

def is_outlier(data, value, threshold=3):
    if len(data) == 0:
        return False
    median = sorted(data)[len(data)//2]
    mad = median_absolute_deviation(data)
    if mad == 0:
        return False
    modified_z_score = 0.6745 * (value - median) / mad
    return modified_z_score > threshold

def median_absolute_deviation(data):
    if len(data) == 0:
        return 0
    median = sorted(data)[len(data)//2]
    return sorted(abs(x - median) for x in data)[len(data)//2]


def most_frequent_element(lst):
    if not lst:
        return None  # 如果列表为空，返回 None

    # 按照元素出现的频率排序
    sorted_lst = sorted(lst, key=lst.count, reverse=True)

    # 出现次数最多的元素是排序后的第一个元素
    most_frequent_item = sorted_lst[0]

    return most_frequent_item



x_errors = []
y_errors = []
cishu=[]
cishu111=[]

while(True):
    clock.tick()  # Track elapsed milliseconds between snapshots().
    img = sensor.snapshot()  # Take a picture and return the image.
    if ppp==1:
        blobs = img.find_blobs([red_threshold1], merge=False)

        if blobs:
            max_blob = find_max(blobs)
            x_error = max_blob[5] - img.width() / 2
            y_error = max_blob[6] - img.height() / 2
            h_error = max_blob[2] * max_blob[3]

            if h_error > 100 and h_error<2000:
                img.draw_rectangle(max_blob[0:4])  # Draw rectangle around the blob
                img.draw_cross(max_blob[5], max_blob[6])  # Draw cross at the center of the blob
                p += x_error + (img.width() / 2)
                q += y_error + (img.height() / 2)
                i += 1
                cishu.append(0)
                cishu111.append(1)

                if i % queding == 0:
                    most_frequent = most_frequent_element(cishu)
                    uart.write('#' + str(p / queding) + '$' + str(q / queding) + '!' + str(most_frequent) + '*' + '\n')
                    print('#' + str(p /queding) + '$' + str(q /queding) + '!' + str(most_frequent) + '*' + '\n')
                    p = 0
                    q = 0
                    i = 0
                    x_errors.clear()
                    y_errors.clear()
                    cishu.clear()

        blobs = img.find_blobs([green_threshold1], merge=False)
        if blobs:
            max_blob = find_max(blobs)
            x_error = max_blob[5] - img.width() / 2
            y_error = max_blob[6] - img.height() / 2
            h_error = max_blob[2] * max_blob[3]

            if h_error > 100 and h_error<2000:
                img.draw_rectangle(max_blob[0:4])  # Draw rectangle around the blob
                img.draw_cross(max_blob[5], max_blob[6])  # Draw cross at the center of the blob
                p += x_error + (img.width() / 2)
                q += y_error + (img.height() / 2)
                i += 1
                cishu.append(1)
                cishu111.append(1)

                if i % queding == 0:
                    most_frequent = most_frequent_element(cishu)
                    uart.write('#' + str(p / queding) + '$' + str(q / queding) + '!' + str(most_frequent) + '*' + '\n')
                    print('#' + str(p /queding) + '$' + str(q /queding) + '!' + str(most_frequent) + '*' + '\n')
                    p = 0
                    q = 0
                    i = 0
                    x_errors.clear()
                    y_errors.clear()
                    cishu.clear()


        blobs = img.find_blobs([blue_threshold1], merge=False)
        if blobs:
            max_blob = find_max(blobs)
            x_error = max_blob[5] - img.width() / 2
            y_error = max_blob[6] - img.height() / 2
            h_error = max_blob[2] * max_blob[3]

            if h_error > 100 and h_error<2000:
                img.draw_rectangle(max_blob[0:4])  # Draw rectangle around the blob
                img.draw_cross(max_blob[5], max_blob[6])  # Draw cross at the center of the blob
                p += x_error + (img.width() / 2)
                q += y_error + (img.height() / 2)
                i += 1
                cishu.append(2)
                cishu111.append(1)

                if i % queding == 0:
                    most_frequent = most_frequent_element(cishu)
                    uart.write('#' + str(p / queding) + '$' + str(q / queding) + '!' + str(most_frequent) + '*' + '\n')
                    print('#' + str(p /queding) + '$' + str(q /queding) + '!' + str(most_frequent) + '*' + '\n')
                    p = 0
                    q = 0
                    i = 0
                    x_errors.clear()
                    y_errors.clear()
                    cishu.clear()


        ##备用情况
        '''
        if not blobs and len(cishu111)==0:
            j=j+1
            if j >10:
                uart.write('#' + str(250) + '$' + str(250) + '!' + str(250) + '*' + '\n')
                print('#' + str(250) + '$' + str(250) + '!' + str(250) + '*' + '\n')
                j=0
        '''




    if uart.any():
        # 读取串口数据
        data222 = uart.read()
        #print("Received data:", data222)
        try:
            data_str = data222.decode('utf-8')
            print("Decoded data:", data_str)
        except UnicodeDecodeError:
            print("Failed to decode data")

        if data_str=="1":
            ppp=1
        if data_str=="0":
            ppp=0
            cishu111.clear()
            p=0
            q=0
            i=0
            j=0
            cishu.clear ()




