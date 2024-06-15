using GUI.Responses;
using System;
using System.Linq;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Threading;

namespace GUI
{
    public partial class JoinRoom : Window
    {
        private DispatcherTimer updateTimer;

        public JoinRoom()
        {
            InitializeComponent();
            StartUpdatingRooms();
        }

        private void StartUpdatingRooms()
        {
            updateTimer = new DispatcherTimer();
            updateTimer.Interval = TimeSpan.FromSeconds(3);
            updateTimer.Tick += UpdateTimer_Tick;
            updateTimer.Start();
        }

        private void UpdateTimer_Tick(object sender, EventArgs e)
        {
            try
            {
                MainWindow.sc.SendMessage(4, new { });

                GetRoomsResponse response = MainWindow.sc.ReceiveResponse<GetRoomsResponse>();
                string[] roomNames = response.Rooms.Split(' ', StringSplitOptions.RemoveEmptyEntries);
                string[] ids = response.IDs.Split(' ', StringSplitOptions.RemoveEmptyEntries);

                RoomButtonsPanel.Children.Clear();

                if (roomNames.Length == ids.Length)
                {
                    for (int i = 0; i < roomNames.Length; i++)
                    {
                        Button roomButton = new Button();
                        roomButton.Content = roomNames[i];
                        roomButton.Tag = ids[i];
                        roomButton.Click += RoomButton_Click;
                        roomButton.Margin = new Thickness(8);
                        roomButton.Height = 40;
                        roomButton.Width = 300;
                        roomButton.FontSize = 24;

                        RoomButtonsPanel.Children.Add(roomButton);
                    }
                }
                else
                {
                    MessageBox.Show("Error: Room names and IDs do not match.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message, "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        private void RoomButton_Click(object sender, RoutedEventArgs e)
        {
            Button roomButton = (Button)sender;
            string roomId = roomButton.Tag.ToString();

            MainWindow.sc.SendMessage(6, new { roomId = int.Parse(roomId) });

            JoinRoomResponse response = MainWindow.sc.ReceiveResponse<JoinRoomResponse>();
            if (response.Status == 1)
            {
                updateTimer.Stop();

                InRoom ir = new InRoom(int.Parse(roomId), false, 0, 0);
                Close();
                ir.ShowDialog();
                ir.Close();
            }
            else
            {
                MessageBox.Show("Can't join room.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);

                Menu men = new Menu();
                Close();
                men.ShowDialog();
                men.Close();
            }
        }

        protected override void OnClosed(EventArgs e)
        {
            base.OnClosed(e);
            updateTimer.Stop();
        }
    }
}