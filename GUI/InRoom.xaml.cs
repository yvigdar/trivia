using GUI.Responses;
using System;
using System.Collections.ObjectModel;
using System.Linq;
using System.Windows;
using System.Windows.Threading;

namespace GUI
{
    public partial class InRoom : Window
    {

        private int roomId;
        private bool isAdmin;
        private DispatcherTimer updateTimer;

        public InRoom(int roomId, bool isAdmin)
        {
            InitializeComponent();
            this.roomId = roomId;
            this.isAdmin = isAdmin;

            if(!isAdmin)
            {
                StartGame.Visibility = Visibility.Collapsed;
                CloseRoom.Visibility = Visibility.Collapsed;
            }
            else
            {
                CloseRoom_Copy.Visibility = Visibility.Collapsed;
            }

            UpdateThing();

            StartUpdatingParticipants();
        }

        private void StartUpdatingParticipants()
        {
            updateTimer = new DispatcherTimer();
            updateTimer.Interval = TimeSpan.FromSeconds(3);
            updateTimer.Tick += UpdateTimer_Tick;
            updateTimer.Start();
        }

        private void UpdateTimer_Tick(object sender, EventArgs e)
        {
            UpdateThing();
        }

        private void UpdateThing()
        {
            try
            {
                MainWindow.sc.SendMessage(5, new { roomId = roomId });

                GetPlayersInRoomResponse response = MainWindow.sc.ReceiveResponse<GetPlayersInRoomResponse>();

                string[] participants = response.Players.Split(' ', StringSplitOptions.RemoveEmptyEntries);

                // Update the admin text
                if (participants.Length > 0)
                {
                    Sigma.Text = "Admin: " + participants[0];
                }

                // Update the participant list
                PlayerListBox.ItemsSource = participants.Skip(1);

            }
            catch (Exception ex)
            {
                MessageBox.Show("Error: " + ex.Message, "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
    }
}