# 打包
# python -m nuitka --standalone --onefile --plugin-enable=multiprocessing --include-package=bleak --include-package=winrt --output-dir=out --remove-output --msvc=latest connect_ble.py

import asyncio
import sys

from bleak import BleakClient


async def main(device_address):
    async with BleakClient(device_address) as client:
        if client.is_connected:
            print("连接成功！")
            # 在这里进行读写操作
        else:
            print("连接失败。")

if __name__ == '__main__':
    address = sys.argv[1]
    # asyncio.run(main("11:22:33:44:55:66"))
    asyncio.run(main(address))
