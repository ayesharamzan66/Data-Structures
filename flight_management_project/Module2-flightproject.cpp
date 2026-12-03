#include <iostream>
#include <fstream>
using namespace std;

struct flight
{
    int id, deptime, ticketprice, delaymin, duration, priority;
    string source, destination, airline, status;
};

struct maxheap
{
    flight f[101]; 
    int count = 0;

    void insertflight(flight newfl)
    {
        if (count == 100)
        {
            cout << "heap is full " << endl;
            return;
        }
        if (searchflight(newfl.id) != -1)
        {
            cout << "id already exist " << endl;
            return;
        }
        calcpriority(newfl);
        count++;
        f[count] = newfl;
        heapifyup(count);
        cout << "flights registered!" << endl;
    }

    int searchflight(int id)
    {
        for (int i = 1; i <= count; i++)
        {
            if (f[i].id == id)
            {
                return i;
            }
        }
        return -1;
    }

    void calcpriority(flight &fl)
    {
        if (fl.status == "Emergency")
        {
            fl.priority = 300 + fl.delaymin;
        }
        else if (fl.status == "Delayed")
        {
            fl.priority = 200 + fl.delaymin;
        }
        else
        {
            fl.priority = 100 + fl.delaymin;
        }
    }

    void swapflight(int a, int b)
    {
        flight temp = f[a];
        f[a] = f[b];
        f[b] = temp;
    }

    bool highpriority(flight a, flight b)
    {
        if (a.priority != b.priority)
        {
            return a.priority > b.priority; // highest score first
        }
        if (a.deptime != b.deptime)
        {
            return a.deptime < b.deptime; // early departure first
        }
        return a.id < b.id; // smaller id first on tie
    }

    void heapifyup(int child)
    {
        while (child > 1)
        {
            int parent = child / 2;

            if (highpriority(f[child], f[parent]))
            {
                swapflight(child, parent);
                child = parent;
            }
            else
                break;
        }
    }

    void heapifydown(int parent)
    {
        while (true)
        {
            int left = 2 * parent;
            int right = 2 * parent + 1;
            int largest = parent;

            if (left <= count && highpriority(f[left], f[largest]))
                largest = left;
            if (right <= count && highpriority(f[right], f[largest])) // '<+' typo fix kar ke '<=' kiya
                largest = right;
            if (largest == parent)
                break;

            swapflight(parent, largest);
            parent = largest;
        }
    }
    void buildmaxheap()
    {
        for (int i = 1; i <= count; i++)
        {
            calcpriority(f[i]);
        }

        for (int i = count / 2; i >= 1; i--)
        {
            heapifydown(i);
        }
    }

    void save()
    {
        ofstream file("priority_flights.txt");
        if (!file.is_open())
        {
            cout << "file cant open" << endl;
            return;
        }
        for (int i = 1; i <= count; i++)
        {
            file << f[i].id << ","
                 << f[i].source << ","
                 << f[i].destination << ","
                 << f[i].airline << ","
                 << f[i].deptime << ","
                 << f[i].duration << ","
                 << f[i].ticketprice << ","
                 << f[i].status << ","
                 << f[i].delaymin << ","
                 << f[i].priority << endl;
        }
        file.close();
        cout << "flights saved" << endl;
    }

    void load()
    {
        ifstream file("priority_flights.txt");
        if (!file.is_open())
        {
            cout << "file not found" << endl;
            return;
        }

        flight heap;
        while (file >> heap.id)
        {
            file.ignore();
            getline(file, heap.source, ',');
            getline(file, heap.destination, ',');
            getline(file, heap.airline, ',');
            file >> heap.deptime;
            file.ignore();
            file >> heap.duration;
            file.ignore();
            file >> heap.ticketprice;
            file.ignore();
            getline(file, heap.status, ',');
            file >> heap.delaymin;
            file.ignore();
            file >> heap.priority;

            if (count < 100 && searchflight(heap.id) == -1)
            {
                calcpriority(heap);
                count++;
                f[count] = heap;
                heapifyup(count);
            }
        }
        file.close();
        cout << "flights loaded" << endl;
    }

    void heapextract()
    {
        if (count == 0)
        {
            cout << "heap is empty" << endl;
            return;
        }
        cout << "flight " << f[1].id << " cleared fortakeoff" << endl;
        f[1] = f[count];
        count--;

        if (count > 0)
            heapifydown(1);
    }

    int calcarrival(int deptime, int duration, int delaymin)
    {
        int hours = deptime / 100;
        int minutes = deptime % 100;
        int departure = hours * 60 + minutes;

        int durhours = duration / 100;
        int durmin = duration % 100;
        int totalduration = durhours * 60 + durmin;

        int arrival = departure + totalduration + delaymin;

        int arrhrs = (arrival / 60) % 24;
        int arrmin = arrival % 60;
        return arrhrs * 100 + arrmin;
    }
};

int main()
{
    maxheap h;
    h.load();
    int choice;
    do
    {
        cout << " \n== Priority runway command == \n";
        cout << "1. register new flight\n";
        cout << "2. view next flight\n";
        cout << "3. clear flight for takeoff\n";
        cout << "4. declare emergency \n";
        cout << "5. report delay on flight\n";
        cout << "6. display departure board\n";
        cout << "0. exit\n";
        cout << "enter ur choice ";
        cin >> choice;

        if (choice == 1)
        {
            flight f;
            cout << "enter flight id ";
            cin >> f.id;
            cin.ignore();
            cout << "enter source ";
            getline(cin, f.source);
            cout << "enter destination ";
            getline(cin, f.destination);
            cout << "enter airline ";
            getline(cin, f.airline);
            cout << "enter departure time (0-12, 630)";
            cin >> f.deptime;
            cout << "enter duration (630)";
            cin >> f.duration;
            cout << "enter ticket price ";
            cin >> f.ticketprice;
            f.status = "Scheduled";
            f.delaymin = 0;

            h.insertflight(f);
        }
        else if (choice == 2)
        {
            if (h.count == 0)
            {
                cout << "no waiting flight!" << endl;
            }
            else
            {
                cout << "flight id " << h.f[1].id << endl;
                cout << "soure " << h.f[1].source << endl;
                cout << "destination " << h.f[1].destination << endl;
                cout << "airline " << h.f[1].airline << endl;
                cout << "departure time " << h.f[1].deptime << endl;
                cout << "duration " << h.f[1].duration << endl;
                cout << "arrival time " << h.calcarrival(h.f[1].deptime, h.f[1].duration, h.f[1].delaymin) << endl;
                cout << "status " << h.f[1].status << endl;
                cout << "priority " << h.f[1].priority << endl;
            }
        }
        else if (choice == 3)
        {
            h.heapextract();
        }
        else if (choice == 4)
        {
            int id;
            cout << "enter flight id ";
            cin >> id;
            int find = h.searchflight(id);
            if (find == -1)
            {
                cout << "flight not found" << endl;
            }
            else
            {
                h.f[find].status = "Emergency";
                h.calcpriority(h.f[find]);
                h.heapifyup(find);

                cout << "emergency declared" << endl;
            }
        }
        else if (choice == 5)
        {
            int id, delay;
            cout << "enter flight id ";
            cin >> id;
            int find = h.searchflight(id);
            if (find != -1)
            {
                cout << "enter delay in minutes ";
                cin >> delay;
                h.f[find].delaymin += delay;
                if (h.f[find].status != "Emergency")
                    h.f[find].status = "Delayed";
                h.calcpriority(h.f[find]);
                h.heapifyup(find);
                cout << "delay updated" << endl;
            }
            else
                cout << "flight not found" << endl;
        }
        else if (choice == 6)
        {
            if (h.count == 0)
            {
                cout << "no flights" << endl;
            }
            else
            {
                maxheap temp = h;
                while (temp.count > 0)
                {
                    flight fl = temp.f[1];
                    cout << "\nflight id " << fl.id
                         << "\nfrom :" << fl.source << " to :" << fl.destination
                         << "\nairline " << fl.airline
                         << "\ndeparture " << fl.deptime
                         << "\narrival time " << temp.calcarrival(fl.deptime, fl.duration, fl.delaymin)
                         << "\nstatus " << fl.status
                         << "\npriority " << fl.priority << endl;
                    temp.f[1] = temp.f[temp.count];
                    temp.count--;
                    if (temp.count > 0)
                        temp.heapifydown(1);
                }
            }
        }
        else if (choice == 0)
        {
            h.save();
            cout << "exiting....\n";
        }
        else
            cout << "invalid choice\n";
    } while (choice != 0);

    return 0;
}