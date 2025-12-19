# BarTender 条码打印
# 打包
# python -m nuitka --standalone --onefile --plugin-enable=multiprocessing --include-package=win32api --output-dir=out --remove-output --msvc=latest printer.py

import argparse
import os.path

import win32api
import win32com.client as win32


class Printer:
    def __init__(self):
        self.btFormat = None

        try:
            self.bt_app = win32.Dispatch("BarTender.Application")
            self.bt_app.Visible = False
        except Exception as e:
            raise Exception(f"Initialize BarTender failure: {str(e)}")

    def open_btw(self, btw_path: str):
        full_path = os.path.join(os.getcwd(), btw_path)
        if not os.path.exists(full_path):
            raise FileNotFoundError(f"No found: {full_path}")
        try:
            formats = self.bt_app.Formats
            self.btFormat = formats.Open(full_path, False, "")
        except Exception as e:
            raise Exception(f"Open model failure: {str(e)}")

    def set_value(self, variate: str, value: str):
        try:
            if self.btFormat:
                self.btFormat.SetNamedSubStringValue(variate, value)
        except Exception as e:
            raise Exception(f"{variate} assignment failure: {str(e)}")

    def printer(self):
        try:
            if self.btFormat:
                self.btFormat.PrintOut(True, False)
        except Exception as e:
            raise Exception(f"Print failure: {str(e)}")

    def close(self):
        try:
            if self.btFormat:
                self.btFormat.Close(0)
                self.btFormat = None
            if self.bt_app:
                self.bt_app.Quit(0)
                win32api.Sleep(1000)
                self.bt_app = None
        except Exception as e:
            raise Exception(f"关闭异常：{str(e)}")

    def run(self, btw_Path: str, data: list[tuple[str, str]]):
        self.open_btw(btw_Path)
        for key, value in data:
            self.set_value(key, value)
        self.printer()
        self.close()


def format_of_sn_change(sn):
    if len(sn) != 10:
        return ""
    year = sn[2]
    month = sn[3]
    day = sn[4:6]
    id_x = sn[6:]

    month = int(month, 16)
    id_x = int(id_x, 16)

    return f"202{year}{month:02d}{day}{id_x:06d}"


# 参数添加，可根据实际情况进行修改
def parse_args():
    parser = argparse.ArgumentParser(description="打印条码脚本")
    parser.add_argument(
        "--sn",
        help="流水号",
    )
    parser.add_argument(
        "--mac",
        help="蓝牙 MAC 地址",
    )
    return parser.parse_args()


def main():
    args = parse_args()
    data = [
        ("material", f"物料编码:{args.material}"),
        ("HW", f"HW:{args.hardware}"),
        ("SW", f"SW:{args.software}"),
        ("IMEI", f"IMEI:{args.imei}"),
        ("ICCID", f"ICCID:{args.iccid}"),
        ("batch", f"SN:{args.sn}"),
        ("SN", f"{format_of_sn_change(args.sn)}"),
        ("QRCode",
         f"#4-{args.sn} {args.mac} 0-{args.imei} {args.iccid}&{args.material}35608{format_of_sn_change(args.sn)}")
    ]
    printer = Printer()
    printer.run("./print.btw", data)  # 打印模板路径
    del printer
    print("printer is completed.")


if __name__ == "__main__":
    main()
