using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace GUI.Responses
{
    public class GetGameResultsResponse
    {
        public int Status { get; set; }
        public List<PlayerResult> Results { get; set; }
    }
}
