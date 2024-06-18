using GUI.Responses;
using System.Collections.Generic;
using System.Linq;
using System.Windows;

namespace GUI
{
    public partial class Results : Window
    {
        public Results(bool hasGameEnded, GetGameResultsResponse initialResponse)
        {
            InitializeComponent();
            string[] gameResultsList;

            if (!hasGameEnded)
            {
                GetGameResultsResponse response = new GetGameResultsResponse();
                response.Status = 0;
                while (response.Status != 2)
                { 
                    MainWindow.sc.SendMessage(14, new { });
                    response = MainWindow.sc.ReceiveResponse<GetGameResultsResponse>();
                    Thread.Sleep(1000);
                }
                gameResultsList = response.Results.Split(' ', StringSplitOptions.RemoveEmptyEntries);
            }
            else
            {
                gameResultsList = initialResponse.Results.Split(' ', StringSplitOptions.RemoveEmptyEntries);
            }

            List<PlayerResult> results = new List<PlayerResult>();
            
            for(int i = 0; i < gameResultsList.Length; i += 4)
            {
                PlayerResult playerResult = new PlayerResult();
                playerResult.Username = gameResultsList[i];
                playerResult.CorrectAnswerCount = int.Parse(gameResultsList[i + 1]);
                playerResult.WrongAnswerCount = int.Parse(gameResultsList[i + 2]);
                playerResult.AverageAnswerTime = int.Parse(gameResultsList[i + 3]);
                results.Add(playerResult);
            }

            DisplayResults(results);
        }

        private void DisplayResults(List<PlayerResult> results)
        {
            ResultsListView.ItemsSource = results;

            if (results.Count > 0)
            {
                PlayerResult winner = results.OrderByDescending(r => r.CorrectAnswerCount).First();
                WinnerTextBlock.Text = $"Winner: {winner.Username}";
            }
        }

        private void BackToMenuButton_Click(object sender, RoutedEventArgs e)
        {
            Menu menu = new Menu();
            Close();
            menu.ShowDialog();
            menu.Close();
        }
    }
}