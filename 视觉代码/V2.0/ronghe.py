import sensor, image, time
from pyb import Pin, LED, UART
import struct

# 模式定义
COLOR_TRACKING_MODE = 1
WAVE_DETECTION_MODE = 2

# 初始化当前模式（默认色块追踪）
current_mode = None

# 初始化串口
uart = UART(3, 115200)
uart.init(115200, bits=8, parity=None, stop=1)

# LED初始化
led_red = LED(1)    # 色块追踪模式指示
led_green = LED(2)  # 波形检测模式指示
led_blue = LED(3)   # 错误/待机指示

# -------------------------- 色块追踪配置与函数 --------------------------
# 颜色阈值
red_threshold = (0, 40, -128, 81, 18, 41)
blue_threshold = (38, 94, -79, -17, -68, -11)
green_threshold = (0, 60, -128, -31, -128, 127)

def init_color_tracking():
    """初始化色块追踪所需的传感器配置"""
    print("执行色块追踪初始化...")
    sensor.reset()  # 重置传感器以确保干净的状态
    sensor.set_pixformat(sensor.RGB565)
    sensor.set_framesize(sensor.QQVGA)
    sensor.set_windowing((10, 0, 126, 120))
    sensor.set_brightness(80)
    sensor.set_auto_whitebal(False)
    sensor.skip_frames(10)  # 等待设置生效
    print("色块追踪初始化完成")
    return True

def find_max_blob(blobs):
    """找到最大的色块"""
    max_size = 0
    max_blob = None
    for blob in blobs:
        if blob[2] * blob[3] > max_size:
            max_blob = blob
            max_size = blob[2] * blob[3]
    return max_blob

def send_color_data(x, y, h, color_code):
    """发送色块追踪数据"""
    # 格式: 0xA5, 模式(1), x, y, h, color_code, 0x5A
    packet = struct.pack("<biiiiib",
                   0xA5,
                   COLOR_TRACKING_MODE,
                   int(x),
                   int(y),
                   int(h),
                   int(color_code),
                   0x5A)
    uart.write(packet)

def color_tracking_loop(img):
    """执行色块追踪逻辑"""
    blobs = img.find_blobs([red_threshold, blue_threshold, green_threshold], merge=False)

    if blobs:
        max_blob = find_max_blob(blobs)
        if max_blob:
            y_error = max_blob[5] - img.width() / 2
            x_error = max_blob[6] - img.height() / 2
            h_error = max_blob[2] * max_blob[3]

            if h_error > 20 and h_error < 3000:
                img.draw_rectangle(max_blob[0:4])
                img.draw_cross(max_blob[5], max_blob[6])

                print(f"[色块] x: {x_error}, y: {y_error}, 大小: {h_error}, 颜色: {max_blob.code()}")
                send_color_data(x_error, y_error, h_error, max_blob.code())
                return True
    return False

# -------------------------- 波形检测配置与函数 --------------------------
# 波形检测相关变量
kpts_low = None  # 占空比小于50%的特征点
kpts_high = None # 占空比大于50%的特征点
roi = (0, 20, 320, 180)  # 感兴趣区域

# 连续检测计数变量
consecutive_low = 0   # 连续检测到占空比小于50%的次数
consecutive_high = 0  # 连续检测到占空比大于50%的次数
REQUIRED_CONSECUTIVE = 3  # 需要连续检测的次数

def init_wave_detection():
    """初始化波形检测所需的传感器配置"""
    global kpts_low, kpts_high, consecutive_low, consecutive_high
    print("执行波形检测初始化...")
    try:
        sensor.reset()  # 重置传感器以确保干净的状态
        sensor.set_framesize(sensor.VGA)
        sensor.set_windowing((320, 240))
        sensor.set_pixformat(sensor.GRAYSCALE)
        sensor.set_auto_gain(False)
        sensor.set_auto_exposure(False)
        sensor.skip_frames(time=1000)

        # 加载特征点文件
        kpts_low = image.load_descriptor("/low_duty_cycle_features.orb")
        kpts_high = image.load_descriptor("/high_duty_cycle_features.orb")

        # 重置连续计数
        consecutive_low = 0
        consecutive_high = 0

        print("波形检测初始化完成")
        return True
    except Exception as e:
        print(f"波形检测初始化失败: {e}")
        return False

def send_wave_data(result, match_count):
    """发送波形检测数据"""
    # 结果编码: 0=未检测, 1=小于50%, 2=大于50%
    result_code = 0
    if result == "小于50%":
        result_code = 1
    elif result == "大于50%":
        result_code = 2

    # 格式: 0xA5, 模式(2), 结果码, 匹配数, 0, 0, 0x5A
    packet = struct.pack("<biiiiib",
                   0xA5,
                   WAVE_DETECTION_MODE,
                   result_code,
                   match_count,
                   0,
                   0,
                   0x5A)
    uart.write(packet)
    print(f"[波形] 连续{REQUIRED_CONSECUTIVE}次检测到{result}，已发送数据")

def wave_detection_loop(img):
    """执行波形检测逻辑，添加连续三次判断"""
    global kpts_low, kpts_high, consecutive_low, consecutive_high

    if kpts_low is None or kpts_high is None:
        return False

    img_roi = img.copy(roi=roi)

    # 提取当前帧的特征点
    kpts_current = img_roi.find_keypoints(
        max_keypoints=150,
        threshold=10,
        normalized=True
    )

    low_match_count = 0
    high_match_count = 0
    low_match = None
    high_match = None

    if kpts_current:
        # 与两种特征点进行匹配
        low_match = image.match_descriptor(kpts_low, kpts_current, threshold=85)
        low_match_count = low_match.count() if low_match else 0

        high_match = image.match_descriptor(kpts_high, kpts_current, threshold=85)
        high_match_count = high_match.count() if high_match else 0

    # 确定检测结果
    detection_threshold = 36
    result = "未检测"
    match_count = 0

    if low_match_count > detection_threshold and low_match_count > high_match_count:
        result = "小于50%"
        match_count = low_match_count
        if low_match:
            img.draw_rectangle(low_match.rect())
            img.draw_cross(low_match.cx() + roi[0], low_match.cy() + roi[1], size=10)
    elif high_match_count > detection_threshold and high_match_count > low_match_count:
        result = "大于50%"
        match_count = high_match_count
        if high_match:
            img.draw_rectangle(high_match.rect())
            img.draw_cross(high_match.cx() + roi[0], high_match.cy() + roi[1], size=10)

    print(f"[波形] 结果: {result}, 匹配点: {match_count}, 连续低: {consecutive_low}, 连续高: {consecutive_high}")

    # 更新连续计数
    if result == "小于50%":
        consecutive_low += 1
        consecutive_high = 0  # 重置另一种波形的计数
        # 检查是否达到连续次数要求
        if consecutive_low >= REQUIRED_CONSECUTIVE:
            send_wave_data(result, match_count)
            consecutive_low = 0  # 发送后重置计数，避免重复发送
    elif result == "大于50%":
        consecutive_high += 1
        consecutive_low = 0  # 重置另一种波形的计数
        # 检查是否达到连续次数要求
        if consecutive_high >= REQUIRED_CONSECUTIVE:
            send_wave_data(result, match_count)
            consecutive_high = 0  # 发送后重置计数，避免重复发送
    else:
        # 未检测到有效波形，重置所有计数
        consecutive_low = 0
        consecutive_high = 0

    return True

# -------------------------- 主程序 --------------------------
def switch_mode(new_mode):
    """切换模式并执行对应初始化"""
    global current_mode

    # 如果是当前模式，无需切换
    if new_mode == current_mode:
        return True

    # 执行新模式的初始化
    if new_mode == COLOR_TRACKING_MODE:
        success = init_color_tracking()
        if success:
            current_mode = new_mode
            led_red.on()
            led_green.off()
            led_blue.off()
            return True
    elif new_mode == WAVE_DETECTION_MODE:
        success = init_wave_detection()
        if success:
            current_mode = new_mode
            led_red.off()
            led_green.on()
            led_blue.off()
            return True

    # 初始化失败时的处理
    led_red.off()
    led_green.off()
    led_blue.on()  # 蓝色LED指示错误
    return False

def check_uart_commands():
    """检查串口指令并处理模式切换"""
    if uart.any():
        cmd = uart.read(1)  # 读取一个字节的指令
        print(f"收到指令: {cmd}")

        if cmd == b'1':
            print("接收到切换到色块追踪模式指令")
            return switch_mode(COLOR_TRACKING_MODE)
        elif cmd == b'2':
            print("接收到切换到波形检测模式指令")
            return switch_mode(WAVE_DETECTION_MODE)
    return False

# 主循环
print("系统启动中...")
# 初始化为色块追踪模式
if not switch_mode(COLOR_TRACKING_MODE):
    print("初始模式设置失败，进入待机状态")

clock = time.clock()
detection_interval = 1000  # 波形检测间隔(毫秒)
last_detection_time = 0

print("系统就绪")
print("发送 '1' 切换到色块追踪模式")
print("发送 '2' 切换到波形检测模式")
print(f"波形检测将在连续{REQUIRED_CONSECUTIVE}次相同结果后发送数据")

while True:
    # 检查串口指令
    #check_uart_commands()
    current_mode = 2
    # 只有在成功设置了模式后才执行检测逻辑
    if current_mode is not None:
        # 获取图像
        img = sensor.snapshot()

        # 根据当前模式执行相应功能
        if current_mode == COLOR_TRACKING_MODE:
            # 色块追踪模式 - 实时处理
            color_tracking_loop(img)
        else:
            # 波形检测模式 - 降低频率处理
            current_time = time.ticks_ms()
            if current_time - last_detection_time > detection_interval:
                wave_detection_loop(img)
                last_detection_time = current_time

        # 显示当前模式和帧率
        mode_text = "色块追踪" if current_mode == COLOR_TRACKING_MODE else "波形检测"
        img.draw_string(0, 0, f"模式: {mode_text}",
                       color=(255, 255, 255) if current_mode == WAVE_DETECTION_MODE else (0, 255, 0))
        img.draw_string(0, 12, f"FPS: {clock.fps():.1f}",
                       color=(255, 255, 255) if current_mode == WAVE_DETECTION_MODE else (0, 255, 0))

    # 短暂延迟
    time.sleep_ms(10)
