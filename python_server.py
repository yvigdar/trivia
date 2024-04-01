import socket

HOST = "127.0.0.1"
PORT = 40000

# makes a socket for the client
try:
    s = socket.socket(socket.AF_NET, socket.SOCK_STREAM)
except:
    print("Failed to create a socket")

# tries to connect to the server
try:
    s.connect((HOST, PORT))
except:
    print("Failed to connect to the server")

# gets input from the user and sends it to the server
while(True):
    i = input("Send to server: ")
    if(i == "Hello"):
        s.sendall(i.encode())
        print(s.recv(5).decode())
    elif(i == "disconnect"):
        break
    else:
        print("Invalid input please enter 'Hello' or 'disconnect'")

s.close()
