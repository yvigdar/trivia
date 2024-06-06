using System;
using System.Collections.Generic;
using System.Net.Sockets;
using System.Text;
using System.Windows;
using GUI.Responses;
using Newtonsoft.Json;

namespace GUI
{
    

    public class ServerConnector
    {
        private const string IP = "127.0.0.1";
        private const int PORT = 40000;
        private Socket? socket;

        public void Connect()
        {
            try
            {
                socket = new Socket(AddressFamily.InterNetwork, SocketType.Stream, ProtocolType.Tcp);
                socket.Connect(IP, PORT);
            }
            catch (SocketException e)
            {
                MessageBox.Show($"Error connecting to server: {e.Message}", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                throw;
            }
        }

        public void Disconnect()
        {
            try
            {
                socket.Close();
            }
            catch (SocketException e)
            {
                Console.WriteLine($"Error closing socket: {e.Message}");
            }
        }

        public void SendMessage(byte messageType, object messageContent)
        {
            try
            {
                byte[] jsonData = JsonSerializer.Serialize(messageContent);
                byte[] code = { messageType };
                byte[] size = BitConverter.GetBytes(jsonData.Length);
                byte[] message = new byte[code.Length + size.Length + jsonData.Length];

                Buffer.BlockCopy(code, 0, message, 0, code.Length);
                Buffer.BlockCopy(size, 0, message, code.Length, size.Length);
                Buffer.BlockCopy(jsonData, 0, message, code.Length + size.Length, jsonData.Length);

                socket.Send(message);
            }
            catch (SocketException e)
            {
                MessageBox.Show($"Error sending message: {e.Message}", "Error",
                    MessageBoxButton.OK, MessageBoxImage.Error);
                throw;
            }
        }

        public T ReceiveResponse<T>()
        {
            try
            {
                byte[] responseCodeBytes = new byte[1];
                socket.Receive(responseCodeBytes);
                byte responseCode = responseCodeBytes[0];

                byte[] responseSizeBytes = new byte[4];
                socket.Receive(responseSizeBytes);
                int responseSize = BitConverter.ToInt32(responseSizeBytes, 0);

                byte[] responseData = new byte[responseSize];
                socket.Receive(responseData);


                if (responseCode == 0) // Error response
                {
                    ErrorResponse errorResponse = JsonDeserializer.Deserialize<ErrorResponse>(responseData);
                    MessageBox.Show($"Error: {errorResponse.Message}", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                    throw new Exception(errorResponse.Message);
                }
                else
                {
                    return JsonDeserializer.Deserialize<T>(responseData);
                }
            }
            catch (SocketException e)
            {
                MessageBox.Show($"Error receiving message: {e.Message}", "Error",
                    MessageBoxButton.OK, MessageBoxImage.Error);
                throw;
            }
        }
    }
}
