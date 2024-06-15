using GUI.Responses;
using System;
using System.Collections.ObjectModel;
using System.Linq;
using System.Linq.Expressions;
using System.Windows;
using System.Windows.Threading;

namespace GUI
{
    public partial class InRoom : Window
    {

        private int roomId;
        private int totalQuestionCount;
        private bool isAdmin;
        private DispatcherTimer updateTimer;
        private int timeee;

        public InRoom(int roomId, bool isAdmin, int timee, int questionsRemaining)
        {
            InitializeComponent();
            this.roomId = roomId;
            this.isAdmin = isAdmin;
            this.totalQuestionCount = questionsRemaining;

            timeee = timee;

            if(!isAdmin)
            {
                StartGame.Visibility = Visibility.Collapsed;
                CloseRoom.Visibility = Visibility.Collapsed;
            }
            else
            {
                Leav123eRoom1.Visibility = Visibility.Collapsed;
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

        protected override void OnClosed(EventArgs e)
        {
            base.OnClosed(e);
            updateTimer.Stop();
        }

        private void UpdateTimer_Tick(object sender, EventArgs e)
        {
            UpdateThing();
        }

        private void UpdateThing()
        {
            try
            {

                MainWindow.sc.SendMessage(12, new { roomId = roomId });
                GetRoomStateResponse response = new GetRoomStateResponse();
                try
                {
                    response = MainWindow.sc.ReceiveResponse<GetRoomStateResponse>();
                }
                catch
                {
                    Menu menu = new Menu();
                    Close();
                    menu.ShowDialog();
                    menu.Close();
                }
                if(response.HasGameBegun)
                {
                    Game game = new Game(response.AnswerTimeOut, response.QuestionCount);
                    Close();
                    game.ShowDialog();
                    game.Close();
                }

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

        private void StartGame_Click(object sender, RoutedEventArgs e)
        {
            MainWindow.sc.SendMessage(11, new { });

            StartGameResponse response = MainWindow.sc.ReceiveResponse<StartGameResponse>();
            if (response.Status == 1)
            {
                Game game = new Game(timeee, totalQuestionCount);
                Close();
                game.ShowDialog();
                game.Close();
            }
            else
            {
                MessageBox.Show("Failed to start the game.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

        private void CloseRoom_Click(object sender, RoutedEventArgs e)
        {
            MainWindow.sc.SendMessage(10, new { });

            CloseRoomResponse response = MainWindow.sc.ReceiveResponse<CloseRoomResponse>();
            if (response.Status == 1)
            {
                Menu menu = new Menu();
                Close();
                menu.ShowDialog();
                menu.Close();
            }
            else
            {
                MessageBox.Show("Failed to close the room.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }
        private void LeaveRoom1(object sender, RoutedEventArgs e)
        {
            MainWindow.sc.SendMessage(13, new { });

            LeaveRoomResponse response = MainWindow.sc.ReceiveResponse<LeaveRoomResponse>();
            if (response.Status == 1)
            {
                Menu menu = new Menu();
                Close();
                menu.ShowDialog();
                menu.Close();
            }
            else
            {
                MessageBox.Show("Failed to leave the room.", "Error", MessageBoxButton.OK, MessageBoxImage.Error);
            }
        }

    }
}