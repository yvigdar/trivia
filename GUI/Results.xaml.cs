using GUI.Responses;
using System.Collections.Generic;
using System.Linq;
using System.Windows;

namespace GUI
{
    public partial class Results : Window
    {
        public Results(List<PlayerResult> results)
        {
            InitializeComponent();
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
        }
    }
}