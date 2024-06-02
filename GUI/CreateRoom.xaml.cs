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
            var request = new
            {
                roomName = name1.Text,
                maxUsers = int.Parse(name3.Text),
                answerTimeout = int.Parse(name2.Text),
                questionCount = int.Parse(name3_Copy.Text)
            };

            MainWindow.sc.SendMessage(7, request);

            var response = MainWindow.sc.ReceiveResponse<CreateRoomResponse>();
            MainWindow.sc.SendMessage(4, new { });

            GetRoomsResponse response1 = MainWindow.sc.ReceiveResponse<GetRoomsResponse>();
            string[] ids = response1.IDs.Split(' ', StringSplitOptions.RemoveEmptyEntries);

            if (response.Status == 1)
            {
                // Pass the roomId to the InRoom constructor
                InRoom ir = new InRoom(int.Parse(ids[ids.Length - 1]), true);

                Close();
                ir.ShowDialog();
                ir.Close();
            }
            else
            {
                MessageBox.Show("Can't create room.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);

                Menu men = new Menu();
                Close();
                men.ShowDialog();
                men.Close();
            }
        }
    }
}