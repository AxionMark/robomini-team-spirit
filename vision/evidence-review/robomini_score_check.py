"""Check the score and recording in a completed or partial Gazebo evidence pack.

Usage: python robomini_score_check.py RoboMini-Midterm-Evidence.zip
       python robomini_score_check.py path/to/results
"""

import argparse
from contextlib import nullcontext
from hashlib import file_digest
import json
from pathlib import Path
import re
from zipfile import BadZipFile, ZipFile


MODES = {
    'fixed': '固定靶',
    'random_fixed': '随机固定靶',
    'small': '小能量机关',
    'big': '大能量机关',
}
REFEREE_LINE = re.compile(
    r'\[rune_referee\]:\s+有效命中:.*?\+(\d+)\s*分.*?累计\s*(\d+)\s*分'
)


def nonnegative_int(value, name):
    if type(value) is not int or value < 0:
        raise ValueError(f'{name} 应为非负整数')
    return value


def audit(path):
    archive = nullcontext() if path.is_dir() else ZipFile(path)
    with archive as zipped:
        open_file = zipped.open if zipped else lambda name: (path / name).open('rb')

        def read_optional(name):
            try:
                with open_file(name) as file:
                    return file.read()
            except (KeyError, FileNotFoundError):
                return None

        with open_file('official-results.json') as file:
            result = json.load(file)
        hits = {
            mode: nonnegative_int(result['mode_hits'][mode], mode) for mode in MODES
        }
        shots = nonnegative_int(result['balls_fired'], 'balls_fired')
        score = nonnegative_int(result['score'], 'score')
        frames = nonnegative_int(result['recorded_frames'], 'recorded_frames')
        if type(result['complete']) is not bool:
            raise ValueError('complete 应为布尔值')

        failures = []
        if sum(hits.values()) > shots:
            failures.append('阶段命中总数超过仿真记录的发射次数。')
        if result['complete'] and (min(hits.values()) < 5 or frames == 0):
            failures.append('通关标记与阶段计数或录制帧数不一致。')
        for mode, name in MODES.items():
            print(f'{name}：{hits[mode]}/5')
        print(f'有效命中 {sum(hits.values())} 次，仿真记录发射 {shots} 次，Gazebo 得分 {score}。')
        print('结果 JSON 标记：' + ('已完成' if result['complete'] else '未完成'))
        if result.get('recovered_from_logs') is True:
            print('结果 JSON 由当次日志重建。')

        digest = result.get('video_sha256')
        if digest is None:
            print('视频校验：结果 JSON 未提供 SHA-256。')
        elif not isinstance(digest, str) or not re.fullmatch(r'[0-9a-fA-F]{64}', digest):
            failures.append('录像 SHA-256 格式无效。')
        else:
            try:
                with open_file('gazebo-midterm.mp4') as movie:
                    actual = file_digest(movie, 'sha256').hexdigest()
            except (KeyError, FileNotFoundError):
                failures.append('找不到原始录像 gazebo-midterm.mp4。')
            else:
                if actual == digest.casefold():
                    print('视频校验：原始 MP4 的 SHA-256 与结果 JSON 一致。')
                else:
                    failures.append('原始 MP4 的 SHA-256 与结果 JSON 不一致。')

        log = read_optional('first-20-referee.log')
        if log is not None:
            entries = REFEREE_LINE.findall(log.decode('utf-8-sig'))
            running_score = 0
            totals_match = True
            for points, total in entries:
                running_score += int(points)
                if running_score != int(total):
                    totals_match = False
            if not totals_match:
                failures.append('裁判日志中的增量分与累计分不一致。')
            if not entries or len(entries) != sum(hits.values()) or running_score != score:
                failures.append('首轮裁判日志中的有效命中数或总分与结果 JSON 不一致。')
            elif totals_match:
                print('裁判日志核对：首轮有效命中数和总分与结果 JSON 一致。')
        else:
            print('裁判日志核对：未提供首轮裁判日志。')

    for failure in failures:
        print(f'异常：{failure}')
    return 1 if failures else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('evidence', type=Path, help='仿真证据 ZIP 或原始结果目录')
    args = parser.parse_args()
    try:
        return audit(args.evidence)
    except (BadZipFile, OSError, ValueError, KeyError, TypeError) as exc:
        parser.exit(2, f'无法读取证据：{exc}\n')


if __name__ == '__main__':
    raise SystemExit(main())
