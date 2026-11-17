#!/usr/bin/env python3
import socket
import os
import json
import sys

# Server listens on all interfaces and this port
HOST = ''
PORT = 50000


def handle_client(conn, addr, buf_size):
    """
    Handle incoming client connection:
    - receive a JSON list of target IPs
    - perform ping and traceroute to each IP (excluding self)
    - compile results and send back as JSON
    """
    print("Connected by {}".format(addr))
    try:

        
        #the number of incoming bytes to receive
        #this is blocking, it doesn't proceed until the client stops sending data
        data = conn.recv(buf_size)
        if not data:
            return
            
        # Parse the list of IP addresses to
        try:
            ip_list = json.loads(data.decode())
        except UnicodeDecodeError:
            print("Received data isn’t valid UTF-8")
        except json.JSONDecodeError:
            print("Received text isn’t valid JSON")
        else:
            print("Parsed IP list:", ip_list)
       
       
        # Determine this host's IP (used to skip self-measurement)
        try:
            local_ip = socket.gethostbyname(socket.gethostname())
        except socket.error:
            local_ip = None

        results = {}
        for ip in ip_list:
            
            if ip == local_ip:
                # skip measuring to self
                continue

            # --- Ping measurement ---
            avg_latency = None
            try:
                ping_out = os.popen("ping -c 4 {}".format(ip)).read()
                for line in ping_out.splitlines():
                    #most likely only rtt should be checked for
                    if 'rtt ' in line or 'round-trip ' in line:
                        parts = line.split('=')[1].split()[0]
                        _, avg_r, _, _ = parts.split('/')
                        avg_latency = float(avg_r)
                        break
            except Exception:
                print("This is exception for ping")
                avg_latency = None

            # --- Traceroute measurement ---
            path = []
            num_hops = 0
            try:
                trace_out = os.popen("traceroute -n {}".format(ip)).read()
                lines = trace_out.splitlines()[1:]
                num_hops = len(lines)
                for line in lines:
                    tokens = line.split()
                    if len(tokens) >= 2 and tokens[1] != '*':
                        path.append(tokens[1])
            except Exception:
                print("This is exception for traceroute")
                path = []
                num_hops = 0

            results[ip] = {
                'latency': avg_latency,
                'num_hops': num_hops,
                'path': path
            }

        # Send back the JSON-encoded results
        response = json.dumps(results)

        print("Response JSON: {}".format(response))

        conn.sendall(response.encode())

    except Exception as e:
        print("Error handling client {}: {}".format(addr, e))



    finally:
        conn.close()


def main():

    if len(sys.argv) < 2:
        sys.exit(1)

    try:
        buf_size = int(sys.argv[1])
    except ValueError:
        print("Invalid Buf size")
        sys.exit(1)



    #socket AF_INET tells OS that it wants to communicate with standard ipv4 protocols
    #socket SOCK_STREAM means TCP socket
    #protocol is left out defaulted to 0
    with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as srv:
        #assigns an open socket to a specific network interface and port (IP address and port number)
        srv.bind((HOST, PORT))
        #listens for incoming connections
        #takes as argument the max connection number that can handle at a time
        srv.listen(5)
        print("Server listening on port {}".format(PORT))
        while True:
            conn, addr = srv.accept()
            # Handle each client connection sequentially
            handle_client(conn, addr, buf_size)


if __name__ == '__main__':
    main()
