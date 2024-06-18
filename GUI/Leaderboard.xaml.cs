using GUI.Responses;
using System;
using System.Collections.Generic;
using System.Collections.ObjectModel;
using System.Linq;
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
    /// Interaction logic for Leaderboard.xaml
    /// </summary>
    public partial class Leaderboard : Window
    {
        public ObservableCollection<string> ButtonStrings { get; set; }

        public Leaderboard()
        {
            MainWindow.sc.SendMessage(8, new { });

            // Receive the response
            GetHighScoreResponse response = MainWindow.sc.ReceiveResponse<GetHighScoreResponse>();
            string[] stats = response.Highscores.Split(' ', StringSplitOptions.RemoveEmptyEntries);

            // Initialize the collection and add some strings
            ButtonStrings = new ObservableCollection<string> { "Top 3", stats[0], stats[1], stats[2] };

            DataContext = this;
            InitializeComponent();

        }
    }
}
