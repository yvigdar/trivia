using GUI.Responses;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Net.WebSockets;
using System.Text;
using System.Threading.Tasks;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Data;
using System.Windows.Documents;
using System.Windows.Input;
using System.Windows.Media;
using System.Windows.Media.Imaging;
using System.Windows.Shapes;

namespace GUI
{
    /// <summary>
    /// Interaction logic for CreateRoom.xaml
    /// </summary>
    public partial class CreateRoom : Window
    {
        public CreateRoom()
        {
            InitializeComponent();
        }

        private void Button_Click(object sender, RoutedEventArgs e)
        {
            var request = new { roomName = "yay", maxUsers = 0, answerTimeout = 0, questionCount = 0};
            try
            {
                request = new {
                    roomName = name1.Text,
                    maxUsers = int.Parse(name3.Text),
                    answerTimeout = int.Parse(name2.Text),
                    questionCount = int.Parse(name3_Copy.Text)
                };
            }
            catch (Exception)
            {
                MessageBox.Show("Error: Can't enter letters in numbers fields");
            }

            if(int.Parse(name3_Copy.Text) > 11)
            {
                MessageBox.Show("Too many questions(max 11)");
                return;
            }

            if (name1.Text.Split(" ").Length > 1)
            {
                MessageBox.Show("Cant name the room with a space");
                return;
            }

            if (int.Parse(name2.Text) < 5)
            {
                MessageBox.Show("Not enough time(atleast 5)");
                return;
            }

            if (int.Parse(name3.Text) <= 0)
            {
                MessageBox.Show("Not enough players");
                return;
            }

            MainWindow.sc.SendMessage(7, request);

            var response = MainWindow.sc.ReceiveResponse<CreateRoomResponse>();

            if (response.Status == 0)
            {
                MessageBox.Show("Can't create room.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);

                Menu men = new Menu();
                Close();
                men.ShowDialog();
                men.Close();
            }
            else
            {
                // Pass the roomId to the InRoom constructor
                InRoom ir = new InRoom(response.Status, true, int.Parse(name2.Text), int.Parse(name3_Copy.Text));

                Close();
                ir.ShowDialog();
                ir.Close();
            }
        }
    }
}