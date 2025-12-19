import os

from cs50 import SQL
from flask import Flask, flash, redirect, render_template, request, session
from flask_session import Session
from werkzeug.security import check_password_hash, generate_password_hash
#
from datetime import datetime
#

from helpers import apology, login_required, lookup, usd

# Configure application
app = Flask(__name__)

# Custom filter
app.jinja_env.filters["usd"] = usd

# Configure session to use filesystem (instead of signed cookies)
app.config["SESSION_PERMANENT"] = False
app.config["SESSION_TYPE"] = "filesystem"
Session(app)

# Configure CS50 Library to use SQLite database
db = SQL("sqlite:///finance.db")


@app.after_request
def after_request(response):
    """Ensure responses aren't cached"""
    response.headers["Cache-Control"] = "no-cache, no-store, must-revalidate"
    response.headers["Expires"] = 0
    response.headers["Pragma"] = "no-cache"
    return response


@app.route("/")
@login_required
def index():
    """Show portfolio of stocks"""
    userID = session.get("user_id")
    ownedStocks = db.execute(
        "SELECT symbol, SUM(shares) AS \"shares\" FROM transactions WHERE user_id = ? and shares > 0", userID)

    if not ownedStocks[0]["shares"]:
        ownedStocks = [{"price": 0, "total": 0, }]
        balance = db.execute("SELECT cash FROM users WHERE id = ?", userID)
        balance = balance[0]["cash"]
        total = balance
        return render_template("index.html", ownedStocks=ownedStocks, balance=balance, total=total)

    # SUM(shares) WHERE type = B - SUM(shares) WHERE type = S
    subtract = db.execute(
        "SELECT SUM(shares) AS \"shares\" FROM transactions WHERE user_id = ? and shares < 0", userID)
    print(f"======SUB=={subtract}=========")
    if subtract[0]["shares"]:
        ownedStocks[0]["shares"] += subtract[0]["shares"]

    value = 0
    # Calculates total value by shares times price for all owned stocks
    #   and determines current Price for stocks
    for stock in ownedStocks:
        currentPrice = lookup(stock["symbol"])
        print(f" == PRICE: {currentPrice} == ")
        if not currentPrice:
            return apology("invalid symbol", 400)
        stock["price"] = (currentPrice["price"])
        stock["total"] = stock["shares"] * stock["price"]
        value += stock["total"]
        print(f" == PRICE: {value} == ")

    balance = db.execute("SELECT cash FROM users WHERE id = ?", userID)
    balance = balance[0]["cash"]
    total = balance + value
    print(f" == PRICE: {total} == ")
    print(ownedStocks)
    return render_template("index.html", ownedStocks=ownedStocks, balance=balance, total=total)


@app.route("/buy", methods=["GET", "POST"])
@login_required
def buy():
    """Buy shares of stock"""
    if request.method == "POST":
        symbol = request.form.get("symbol")
        shares = request.form.get("shares")

        if not symbol or not shares:
            return apology("missing data", 400)

        stock = lookup(symbol)
        if not stock:
            return apology("invalid symbol", 400)

        try:
            if int(shares) <= 0:
                return apology("invalid amount", 400)
        except ValueError:
            return apology("invalid shares", 400)

        # SELECT how much cash the user currently has in users.
        userID = session.get("user_id")
        cash = db.execute("SELECT cash FROM users WHERE id = ?", userID)
        cash = cash[0]["cash"]

        stockValue = stock["price"] * int(shares)
        if cash < stockValue:
            return apology("not enough cash", 403)

        db.execute("UPDATE users SET cash = ? WHERE id = ?", cash - stockValue, userID)
        db.execute("INSERT INTO transactions(user_id, symbol, shares, price, time) VALUES(?, ?, ?, ?, ?)",
                   userID, stock["symbol"], shares, stock["price"] * int(shares), datetime.now())
        # db.execute("INSERT ")
        # success = "Successfully Bought."
        # return render_template("buy.html", success=success)
        return redirect("/")
    else:
        return render_template("buy.html")


@app.route("/history")
@login_required
def history():
    """Show history of transactions"""
    userID = session.get("user_id")
    stocks = db.execute(
        "SELECT symbol, shares, price, time FROM transactions WHERE user_id = ?", userID)

    return render_template("history.html", stocks=stocks)
    return apology("TODO")


@app.route("/login", methods=["GET", "POST"])
def login():
    """Log user in"""

    # Forget any user_id
    session.clear()

    # User reached route via POST (as by submitting a form via POST)
    if request.method == "POST":
        # Ensure username was submitted
        if not request.form.get("username"):
            return apology("must provide username", 403)

        # Ensure password was submitted
        elif not request.form.get("password"):
            return apology("must provide password", 403)

        # Query database for username
        rows = db.execute(
            "SELECT * FROM users WHERE username = ?", request.form.get("username")
        )

        # Ensure username exists and password is correct
        if len(rows) != 1 or not check_password_hash(
            rows[0]["hash"], request.form.get("password")
        ):
            return apology("invalid username and/or password", 403)

        # Remember which user has logged in
        session["user_id"] = rows[0]["id"]

        # Redirect user to home page
        return redirect("/")

    # User reached route via GET (as by clicking a link or via redirect)
    else:
        return render_template("login.html")


@app.route("/logout")
def logout():
    """Log user out"""

    # Forget any user_id
    session.clear()

    # Redirect user to login form
    return redirect("/")


@app.route("/quote", methods=["GET", "POST"])
@login_required
def quote():
    """Get stock quote."""
    if request.method == "POST":
        symbol = request.form.get("symbol")
        if not symbol:
            return apology("missing symbol", 400)

        stock = lookup(symbol)
        # "name": quote_data["companyName"],
        # "price": quote_data["latestPrice"],
        # "symbol": symbol.upper()

        if not stock:
            return apology("invalid symbol", 400)

        return render_template("quoted.html", stock=stock)
    else:
        return render_template("quote.html")


@app.route("/register", methods=["GET", "POST"])
def register():
    """Register user"""
    if request.method == "POST":
        username = request.form.get("username")
        password = request.form.get("password")
        confirmation = request.form.get("confirmation")

        if not username:
            return apology("must provide username", 400)
        elif not password or not confirmation:
            return apology("must provide password", 400)
        elif not password == confirmation:
            return apology("passwords do not match", 400)
        try:
            db.execute("INSERT INTO users (username, hash) VALUES(?, ?)",
                       username, generate_password_hash(password))
        except ValueError:
            return apology("username already exists", 400)

        return redirect("/")
    else:
        return render_template("register.html")


@app.route("/sell", methods=["GET", "POST"])
@login_required
def sell():
    """Sell shares of stock"""
    userID = session.get("user_id")
    if request.method == "POST":
        symbol = request.form.get("symbol")
        if symbol == "Select":
            return apology("no stock selected", 403)
        # if somehow stock not owned return error
        ownedShares = db.execute(
            "SELECT SUM(shares) AS shares FROM transactions WHERE symbol = ? and shares > 0", symbol)
        # maybe check database for stock owned
        shares = request.form.get("shares")
        if not shares:
            return apology("missing shares", 403)
        try:
            shares = int(shares)
            if int(shares) <= 0:
                return apology("invalid shares", 403)
        except ValueError:
            return apology("invalid shares", 403)

        if ownedShares[0]["shares"] < shares:
            return apology("you do not own that many shares", 400)

        stock = lookup(symbol)
        if not stock:
            return apology("invalid symbol", 400)

        stockValue = stock["price"] * shares
        cash = db.execute("SELECT cash FROM users WHERE id = ?", userID)
        cash = cash[0]["cash"]

        db.execute("UPDATE users SET cash = ? WHERE id = ?", cash + stockValue, userID)
        db.execute("INSERT INTO transactions(user_id, symbol, shares, price, time) VALUES(?, ?, ?, ?, ?)",
                   userID, stock["symbol"], - shares, stock["price"] * int(shares), datetime.now())
        # success = "Successfully Bought."
        # return render_template("buy.html", success=success)
        return redirect("/")
    else:
        owned = db.execute(
            "SELECT DISTINCT symbol FROM transactions WHERE user_id = ? and shares > 0", userID)
        print(owned)
        return render_template("sell.html", stocks=owned, len=len(owned))
    return apology("TODO")


@app.route("/password", methods=["GET", "POST"])
def password():
    if request.method == "POST":
        password = request.form.get("password")
        new = request.form.get("new")
        confirmation = request.form.get("confirmation")

        if not password or not new or not confirmation:
            return apology("must provide password", 400)
        elif password == new:
            return apology("new password must be different", 400)
        elif not new == confirmation:
            return apology("passwords do not match", 400)

        passwordHash = db.execute("SELECT hash FROM users WHERE id = ?", session.get("user_id"))
        print(f"=====passwordHash: {passwordHash} ===========")
        print(f"=====password: {generate_password_hash(password)} ===========")

        # if not generate_password_hash(password) == passwordHash[0]["hash"]:
        if not check_password_hash(passwordHash[0]["hash"], password):
            return apology("invalid password", 403)

        db.execute("UPDATE users SET hash = ? WHERE id = ?",
                   generate_password_hash(new), session.get("user_id"))
        """Log user out"""
        # Forget any user_id
        session.clear()
        # Redirect user to login form
        return redirect("/")
    else:
        return render_template("password.html")
