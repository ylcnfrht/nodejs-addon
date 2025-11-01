const addon = require('./build/Release/fibonacci.node');

function fibJS(n) {
  if (n <= 1) return n;
  return fibJS(n - 1) + fibJS(n - 2);
}

console.time('js');
console.log('JS Fibonacci(40) =', fibJS(40));
console.timeEnd('js');

console.time('native-sync');
console.log('Sync Fibonacci(40) =', addon.FibonacciSync(40));
console.timeEnd('native-sync');

console.time('native-async');
addon.FibonacciAsync(40, (err, result) => {
  if (err) throw err;
  console.timeEnd('native-async');
  console.log('Async Fibonacci(40) =', result);
});



