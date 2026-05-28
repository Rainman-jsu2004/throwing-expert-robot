import sensor, time, image, os

# 初始化摄像头
sensor.reset()

# 传感器设置
sensor.set_framesize(sensor.VGA)
sensor.set_windowing((320, 240))  # 使用320x240的窗口
sensor.set_pixformat(sensor.GRAYSCALE)  # 灰度模式，特征点检测不需要彩色

# 摄像头校准
sensor.skip_frames(time=2000)  # 等待2秒让传感器稳定
sensor.set_auto_gain(False)    # 关闭自动增益，保持曝光稳定
sensor.set_auto_exposure(False) # 关闭自动曝光

roi = (0, 20, 320, 180) # 感兴趣区域 (x, y, w, h)，聚焦于波形区域

# 特征点保存路径和文件名
FEATURE_FILE = "./high_duty_cycle_features.orb"

sensor.reset()
sensor.set_pixformat(sensor.RGB565)
sensor.set_framesize(sensor.QVGA)
sensor.skip_frames(time = 2000)

# 绘制特征点的函数
def draw_keypoints(img, kpts):
    if kpts:
        print(f"成功提取到 {len(kpts)} 个特征点")
        img.draw_keypoints(kpts)  # 在图像上绘制特征点
        sensor.flush()  # 刷新显示
        time.sleep_ms(2000)  # 显示2秒让用户确认

# 检查是否已有特征点文件
if FEATURE_FILE in os.listdir("/"):
    print(f"警告：{FEATURE_FILE} 已存在！")
    print("3秒后将覆盖现有文件...(按复位键取消)")
    time.sleep_ms(3000)

# 提示用户准备
print("请将需要识别的物体放在摄像头前")
print("3秒后开始提取特征点...")
for i in range(3, 0, -1):
    print(i)
    time.sleep_ms(1000)

# 捕获图像并提取特征点
img = sensor.snapshot().rotation_corr(x_rotation = 90,
                                     y_rotation = 90,
                                     z_rotation =90)
# 设置感兴趣区域
img = img.copy(roi=roi)
kpts = img.find_keypoints(
    max_keypoints=150,    # 最大特征点数量
    threshold= 10, # 10,         # 特征点检测阈值
    scale_factor=1.2,     # 缩放因子
    normalized=False      # 允许多尺度匹配
)

# 检查是否成功提取特征点
if kpts:
    # 显示提取到的特征点
    draw_keypoints(img, kpts)

    # 保存特征点到文件
    try:
        image.save_descriptor(kpts, FEATURE_FILE)
        print(f"特征点已成功保存到 {FEATURE_FILE}")
        print("可以在检测程序中加载此文件使用")
    except Exception as e:
        print(f"保存特征点失败: {e}")
else:
    print("无法提取特征点，请尝试：")
    print("1. 确保物体有丰富的纹理")
    print("2. 调整光线条件")
    print("3. 降低threshold值")

# 完成提示
print("操作完成，可关闭程序")
while True:
    time.sleep_ms(1000)
