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
    public partial class Personal : Window
    {
        public ObservableCollection<string> ButtonStrings { get; set; }

        public Personal()
        {
            DataContext = this;

            // Send a request to get personal statistics
            MainWindow.sc.SendMessage(9, new { });

            // Receive the response
            GetPersonalStatsResponse response = MainWindow.sc.ReceiveResponse<GetPersonalStatsResponse>();
            string[] stats = response.UserStatistics.Split(' ', StringSplitOptions.RemoveEmptyEntries);

            ButtonStrings = new ObservableCollection<string>
            {
                "Average answer time",
                $"{stats[0]}",
                "Number of correct answers",
                $"{stats[1]}",
                "Number of total answers",
                $"{stats[2]}",
                "Number of player games",
                $"{stats[3]}",
                "Score",
                $"{stats[4]}"
            };
            InitializeComponent();
            
        }
    }
}