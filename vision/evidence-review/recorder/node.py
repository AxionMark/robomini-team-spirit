import cv2
import numpy as np


def seconds(stamp):
    return stamp.sec + stamp.nanosec * 1e-9


def image_bgr(msg):
    if msg.encoding not in ('bgr8', 'rgb8') or msg.step < 3 * msg.width:
        raise ValueError(f'Unsupported ROS image: {msg.encoding}, stride {msg.step}')
    rows = np.frombuffer(msg.data, dtype=np.uint8).reshape(msg.height, msg.step)
    frame = rows[:, :3 * msg.width].reshape(msg.height, msg.width, 3)
    return cv2.cvtColor(frame, cv2.COLOR_RGB2BGR) if msg.encoding == 'rgb8' else frame.copy()
