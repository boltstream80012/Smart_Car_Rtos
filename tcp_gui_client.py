import queue
import socket
import threading
import tkinter as tk
from tkinter import messagebox, scrolledtext


class TCPControlGUI:
    def __init__(self, root: tk.Tk) -> None:
        self.root = root
        self.root.title("ESP32 SmartCar TCP 控制")
        self.root.geometry("760x560")
        self.root.minsize(700, 520)

        self.sock = None
        self.recv_thread = None
        self.running = False
        self.msg_queue: queue.Queue[str] = queue.Queue()

        self.host_var = tk.StringVar(value="192.168.43.242")
        self.port_var = tk.StringVar(value="100")
        self.speed_var = tk.StringVar(value="120")
        self.custom_var = tk.StringVar()

        self._build_ui()
        self._poll_queue()

    def _build_ui(self) -> None:
        top = tk.Frame(self.root, padx=12, pady=10)
        top.pack(fill=tk.X)

        tk.Label(top, text="ESP32 IP:").pack(side=tk.LEFT)
        tk.Entry(top, textvariable=self.host_var, width=18).pack(side=tk.LEFT, padx=(6, 10))

        tk.Label(top, text="端口:").pack(side=tk.LEFT)
        tk.Entry(top, textvariable=self.port_var, width=8).pack(side=tk.LEFT, padx=(6, 12))

        self.btn_connect = tk.Button(top, text="连接", width=10, command=self.connect)
        self.btn_connect.pack(side=tk.LEFT)

        self.btn_disconnect = tk.Button(top, text="断开", width=10, command=self.disconnect, state=tk.DISABLED)
        self.btn_disconnect.pack(side=tk.LEFT, padx=(8, 0))

        cmd_frame = tk.LabelFrame(self.root, text="方向控制", padx=12, pady=12)
        cmd_frame.pack(fill=tk.X, padx=12, pady=(2, 8))

        tk.Button(cmd_frame, text="FRONT", width=12, command=lambda: self.send_command("FRONT")).grid(row=0, column=1, padx=6, pady=6)
        tk.Button(cmd_frame, text="LEFT", width=12, command=lambda: self.send_command("LEFT")).grid(row=1, column=0, padx=6, pady=6)
        tk.Button(cmd_frame, text="STOP", width=12, command=lambda: self.send_command("STOP")).grid(row=1, column=1, padx=6, pady=6)
        tk.Button(cmd_frame, text="RIGHT", width=12, command=lambda: self.send_command("RIGHT")).grid(row=1, column=2, padx=6, pady=6)
        tk.Button(cmd_frame, text="BACK", width=12, command=lambda: self.send_command("BACK")).grid(row=2, column=1, padx=6, pady=6)
        tk.Button(cmd_frame, text="TURN_AROUND", width=16, command=lambda: self.send_command("TURN_AROUND")).grid(row=3, column=1, padx=6, pady=6)

        speed_frame = tk.LabelFrame(self.root, text="速度控制", padx=12, pady=10)
        speed_frame.pack(fill=tk.X, padx=12, pady=(0, 8))

        tk.Label(speed_frame, text="速度值(整数):").pack(side=tk.LEFT)
        tk.Entry(speed_frame, textvariable=self.speed_var, width=10).pack(side=tk.LEFT, padx=(8, 10))
        tk.Button(speed_frame, text="发送 SPEED + 数值", command=self.send_speed).pack(side=tk.LEFT)

        custom_frame = tk.LabelFrame(self.root, text="自定义指令", padx=12, pady=10)
        custom_frame.pack(fill=tk.X, padx=12, pady=(0, 8))

        tk.Entry(custom_frame, textvariable=self.custom_var).pack(side=tk.LEFT, fill=tk.X, expand=True)
        tk.Button(custom_frame, text="发送", width=10, command=self.send_custom).pack(side=tk.LEFT, padx=(10, 0))

        log_frame = tk.LabelFrame(self.root, text="日志", padx=8, pady=8)
        log_frame.pack(fill=tk.BOTH, expand=True, padx=12, pady=(0, 12))

        self.log_text = scrolledtext.ScrolledText(log_frame, wrap=tk.WORD, state=tk.DISABLED)
        self.log_text.pack(fill=tk.BOTH, expand=True)

        hint = (
            "提示: 请先在串口监视器查看 ESP32 打印的本机IP，然后填入上方 IP。"
            "\nESP32 代码按行解析指令，本工具会自动在每条指令末尾追加换行符。"
        )
        tk.Label(self.root, text=hint, anchor="w", justify=tk.LEFT, fg="#555").pack(fill=tk.X, padx=12, pady=(0, 8))

        self.root.protocol("WM_DELETE_WINDOW", self.on_close)

    def _append_log(self, msg: str) -> None:
        self.log_text.config(state=tk.NORMAL)
        self.log_text.insert(tk.END, msg + "\n")
        self.log_text.see(tk.END)
        self.log_text.config(state=tk.DISABLED)

    def _poll_queue(self) -> None:
        while not self.msg_queue.empty():
            self._append_log(self.msg_queue.get())
        self.root.after(120, self._poll_queue)

    def _set_connected_ui(self, connected: bool) -> None:
        self.btn_connect.config(state=tk.DISABLED if connected else tk.NORMAL)
        self.btn_disconnect.config(state=tk.NORMAL if connected else tk.DISABLED)

    def connect(self) -> None:
        host = self.host_var.get().strip()
        port_text = self.port_var.get().strip()

        if not host:
            messagebox.showerror("参数错误", "请输入 ESP32 IP")
            return
        if not port_text.isdigit():
            messagebox.showerror("参数错误", "端口必须是整数")
            return

        port = int(port_text)

        try:
            sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            sock.settimeout(3.0)
            sock.connect((host, port))
            sock.settimeout(0.5)
            self.sock = sock
            self.running = True
            self.recv_thread = threading.Thread(target=self._recv_loop, daemon=True)
            self.recv_thread.start()
            self._set_connected_ui(True)
            self._append_log(f"[INFO] 已连接 {host}:{port}")
        except Exception as exc:
            self._append_log(f"[ERROR] 连接失败: {exc}")
            messagebox.showerror("连接失败", str(exc))

    def disconnect(self) -> None:
        self.running = False
        if self.sock:
            try:
                self.sock.shutdown(socket.SHUT_RDWR)
            except OSError:
                pass
            try:
                self.sock.close()
            except OSError:
                pass
        self.sock = None
        self._set_connected_ui(False)
        self._append_log("[INFO] 已断开连接")

    def _recv_loop(self) -> None:
        while self.running and self.sock:
            try:
                data = self.sock.recv(1024)
                if not data:
                    self.msg_queue.put("[INFO] 服务器关闭连接")
                    break
                text = data.decode("utf-8", errors="replace").strip()
                if text:
                    self.msg_queue.put(f"[RECV] {text}")
            except socket.timeout:
                continue
            except OSError as exc:
                self.msg_queue.put(f"[ERROR] 接收异常: {exc}")
                break

        self.running = False
        self.msg_queue.put("[INFO] 接收线程结束")
        self.root.after(0, lambda: self._set_connected_ui(False))

    def _send_line(self, line: str) -> None:
        if not self.sock or not self.running:
            messagebox.showwarning("未连接", "请先连接到 ESP32")
            return

        send_text = line.strip()
        if not send_text:
            return

        try:
            payload = (send_text + "\n").encode("utf-8")
            self.sock.sendall(payload)
            self._append_log(f"[SEND] {send_text}")
        except OSError as exc:
            self._append_log(f"[ERROR] 发送失败: {exc}")
            self.disconnect()

    def send_command(self, cmd: str) -> None:
        self._send_line(cmd)

    def send_speed(self) -> None:
        speed_text = self.speed_var.get().strip()
        if not speed_text.isdigit():
            messagebox.showerror("参数错误", "速度必须是整数")
            return

        # ESP32 当前逻辑要求先发 SPEED，再发整数速度值。
        self._send_line("SPEED")
        self._send_line(speed_text)

    def send_custom(self) -> None:
        self._send_line(self.custom_var.get())

    def on_close(self) -> None:
        self.disconnect()
        self.root.destroy()


def main() -> None:
    root = tk.Tk()
    TCPControlGUI(root)
    root.mainloop()


if __name__ == "__main__":
    main()
