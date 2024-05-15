using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;


namespace GUI.Responses
{
    internal class GetRoomsResponse
    {
        public int Status { get; set; }
        public string Rooms { get; set; }
        public string IDs { get; set; }
    }
}
