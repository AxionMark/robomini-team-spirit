import cv2


def label(image, message, x, y, color=(235, 240, 246), size=0.66):
    cv2.putText(image, message, (x, y), cv2.FONT_HERSHEY_SIMPLEX, size, (21, 24, 29), 4, cv2.LINE_AA)
    cv2.putText(image, message, (x, y), cv2.FONT_HERSHEY_SIMPLEX, size, color, 1, cv2.LINE_AA)
