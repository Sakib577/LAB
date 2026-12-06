void wait()
{
    unique_lock<mutex> lock(mtx);
    while (S <= 0)
    {
        cv.wait(lock);
    }
    S--;
}