import socket
import sys
import json
import threading

CF = 'config.txt'
PORT = 50000

def readCF(): # Divazei to configurations file kai epistrefei ena 
    ip_map = {}    # dictionary me ta onomata twn host kai tis IP
    with open(CF, 'r') as f:
        for line in f:
            nm, ip = line.strip().split()
            ip_map[nm] = ip
    return ip_map

def connect(s_ip, h_ip): # Stelnei trigger ston server me ta IP twn 
    try:                     # hosts kai episterfei ta apotelesmata
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as s:
            s.connect((s_ip, PORT))
            s.sendall(json.dumps(h_ip).encode())
            result = s.recv(65536)  # max 64KB
            return json.loads(result.decode())
    except Exception as e:
        print("cannot connect to server {}: {}".format(s_ip, e))
        return None

def translate_traceroute(p_ip, ip_map): # IP->name
    return [nm for ip in p_ip for nm, val in ip_map.items() if val == ip]

def main():
    assert(len(sys.argv)<=9) # max 8 host

    h_nm = sys.argv[1:] # vale h_nm ta host names
    ip_map = readCF()
    h_ips = [ip_map[h] for h in h_nm] # name->IP

    f_res = {}

    threads = []
    lock = threading.Lock()

    def handle_server(s_ip): # trexei se kathe thread kai apothkeuei sto f_res
        rs = connect(s_ip, h_ips)
        if rs:
            with lock:
                for pair, data in rs.items():
                    path_nms = translate_traceroute(data["path"], ip_map)
                    data["path_names"] = path_nms
                    f_res[pair] = data

    for ip in h_ips: # kanei thread gia kathe host
        t = threading.Thread(target=handle_server, args=(ip,))
        threads.append(t)
        t.start()

    for t in threads: 
        t.join()

    with open("netw_rep.json", "w") as f: # results sto json file
        json.dump(f_res, f, indent=2)


if __name__ == "__main__":
    main()
